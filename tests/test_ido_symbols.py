import importlib.util
import io
import os
from pathlib import Path
import struct
import subprocess
import sys
import tempfile
import unittest

from elftools.elf.elffile import ELFFile

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools'))
from ido_symbols import ecoff_functions
from match import classified_sources

SPEC = importlib.util.spec_from_file_location('draft_score', ROOT / 'tools/draft-score.py')
score = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(score)


class IdoProcedureTest(unittest.TestCase):
  @classmethod
  def setUpClass(cls):
    scratch = ROOT / '.wiswa-ci/tmp'
    scratch.mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory(dir=scratch) as directory:
      directory = Path(directory)
      source = directory / 'procedures.c'
      output = directory / 'procedures.o'
      source.write_text(
          'extern int external(int);\n'
          'static int private(int count) {\n'
          ' int i, result = 0;\n'
          ' for (i = 0; i < count; ++i) result += external(i);\n'
          ' return result;\n}\n'
          'int public(int count) { return private(count) + private(count + 1); }\n')
      subprocess.run([str(ROOT / '.wiswa-ci/toolchains/ido-5.3/cc'), '-non_shared',
                      '-G0', '-mips2', '-O3', '-c', str(source), '-o', str(output)],
                     env={**os.environ, 'TMPDIR': str(directory)}, check=True)
      cls.binary = output.read_bytes()
    cls.entries = {'private': '0x80001000', 'public': '0x80002000'}

  def elf(self, binary=None):
    return ELFFile(io.BytesIO(self.binary if binary is None else binary))

  def test_private_procedure_extents_cover_compiler_output(self):
    elf = self.elf()
    extents = score.unit_extents(elf, self.entries)
    self.assertEqual(set(extents), set(self.entries))
    exported = {symbol.name for symbol in elf.get_section_by_name('.symtab').iter_symbols()
                if symbol['st_info']['type'] == 'STT_FUNC'
                and isinstance(symbol['st_shndx'], int)}
    self.assertEqual(exported, {'public'})
    self.assertGreater(extents['private'][1], 0)
    self.assertGreater(extents['public'][0], extents['private'][0])
    self.assertEqual(extents, ecoff_functions(self.elf()))
    for entries in ({'public': '0x80002000'}, {**self.entries, 'missing': '0x80003000'}):
      with self.assertRaisesRegex(ValueError, 'every compilation-unit procedure'):
        score.unit_extents(self.elf(), entries)

  def test_malformed_debug_tables_and_missing_ends_are_rejected(self):
    debug = self.elf().get_section_by_name('.mdebug')['sh_offset']
    header = struct.unpack_from('>HH23I', self.binary, debug)[2:]
    mutations = [(debug, '>H', 0), (debug + 2, '>H', 0),
                 (debug + 32, '>I', 0x7fffffff), (debug + 76, '>I', 0x7fffffff),
                 (header[6], '>I', 0x7fffffff)]
    for index in range(header[7]):
      offset = header[8] + index * 12
      _, _, flags = struct.unpack_from('>3I', self.binary, offset)
      if flags >> 26 == 8 and (flags >> 21) & 31 == 1:
        mutations.append((offset + 4, '>I', 0))
        break
    self.assertEqual(len(mutations), 6)
    for offset, format, value in mutations:
      with self.subTest(offset=offset):
        binary = bytearray(self.binary)
        struct.pack_into(format, binary, offset, value)
        with self.assertRaises(ValueError):
          score.unit_extents(self.elf(binary), self.entries)

  def test_procedure_gaps_and_disagreement_with_elf_are_rejected(self):
    debug = self.elf().get_section_by_name('.mdebug')['sh_offset']
    header = struct.unpack_from('>HH23I', self.binary, debug)[2:]
    binary = bytearray(self.binary)
    for index in range(header[7]):
      offset = header[8] + index * 12
      _, size, flags = struct.unpack_from('>3I', binary, offset)
      if flags >> 26 == 8 and (flags >> 21) & 31 == 1:
        struct.pack_into('>I', binary, offset + 4, size - 4)
        break
    with self.assertRaisesRegex(ValueError, 'every instruction exactly once'):
      score.unit_extents(self.elf(binary), self.entries)
    binary = bytearray(self.binary)
    table = self.elf().get_section_by_name('.symtab')
    for index, symbol in enumerate(table.iter_symbols()):
      if symbol.name == 'public' and isinstance(symbol['st_shndx'], int):
        struct.pack_into('>I', binary, table['sh_offset'] + 16 * index + 8, 4)
        break
    with self.assertRaisesRegex(ValueError, 'ELF and ECOFF'):
      score.unit_extents(self.elf(binary), self.entries)

  def test_unit_classification_rejects_duplicate_and_exact_functions(self):
    source = 'src/n64/drafts/unit.c'
    draft = {'functions': self.entries}
    self.assertEqual(classified_sources({}, {source: draft}), {source})
    for exact, drafts in (
        ({'src/common/exact.c': {'public': '0x80002000'}}, {source: draft}),
        ({}, {source: draft, 'src/n64/drafts/other.c': {
            'function': 'other', 'address': '0x80002000'}}),
        ({}, {source: {**draft, 'function': 'public'}}),
        ({}, {source: {'functions': {}}}),
    ):
      with self.assertRaises(ValueError):
        classified_sources(exact, drafts)


if __name__ == '__main__':
  unittest.main()
