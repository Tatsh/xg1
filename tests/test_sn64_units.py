import io
from pathlib import Path
import struct
import subprocess
import sys
import tempfile
import unittest

from elftools.elf.elffile import ELFFile

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools'))

from sn64 import ASSEMBLER, ROOT, function_metadata, unit_function_metadata


class Sn64UnitMetadataTest(unittest.TestCase):
  @classmethod
  def setUpClass(cls):
    scratch = ROOT / '.wiswa-ci/tmp'
    scratch.mkdir(parents=True, exist_ok=True)
    cls.directory = tempfile.TemporaryDirectory(dir=scratch)
    cls.addClassCleanup(cls.directory.cleanup)
    source = Path(cls.directory.name) / 'unit.s'
    output = source.with_suffix('.o')
    link = source.with_suffix('.lnk')
    cls.assembly = ('.text\n.align 2\n.globl first\n.ent first\nfirst:\n'
                    '.set noreorder\n jal external\n nop\n jr $31\n nop\n.end first\n'
                    '.align 2\n.globl second\n.ent second\nsecond:\n'
                    ' li.s $f0,1.0\n jr $31\n nop\n.end second\n')
    source.write_bytes(cls.assembly.replace('\n', '\r\n').encode())
    subprocess.run([str(ROOT / '.wiswa-ci/toolchains/host/wibo-1.2.0'),
                    str(ASSEMBLER), '-mips3', '-mfp64', '-G0', '-o', str(link),
                    str(source)], check=True, stdout=subprocess.DEVNULL)
    subprocess.run([str(ROOT / '.wiswa-ci/toolchains/psyq-parser-probe/psyq-obj-parser'),
                    str(link), '-o', str(output), '-b', '-n'], check=True,
                   stdout=subprocess.DEVNULL)
    cls.binary = output.read_bytes()

  def test_complete_unit_preserves_instructions_data_and_relocations(self):
    changed = unit_function_metadata(self.binary, self.assembly, ['first', 'second'])
    original = ELFFile(io.BytesIO(self.binary))
    updated = ELFFile(io.BytesIO(changed))
    symbols = updated.get_section_by_name('.symtab')
    first = symbols.get_symbol_by_name('first')[0]
    second = symbols.get_symbol_by_name('second')[0]
    self.assertEqual((first['st_value'], first['st_size']), (0, 16))
    self.assertEqual((second['st_value'], second['st_size']), (16, 16))
    self.assertEqual(updated.get_section_by_name('.text')['sh_size'], 32)
    for section in original.iter_sections():
      if section.name != '.symtab' and section['sh_type'] != 'SHT_NOBITS':
        self.assertEqual(section.data(), updated.get_section_by_name(section.name).data())
    differences = {i for i, (a, b) in enumerate(zip(self.binary, changed)) if a != b}
    size_bytes = set()
    for index, symbol in enumerate(symbols.iter_symbols()):
      if symbol.name in ('first', 'second'):
        size_bytes.update(range(symbols['sh_offset'] + index * symbols['sh_entsize'] + 8,
                                symbols['sh_offset'] + index * symbols['sh_entsize'] + 12))
    self.assertTrue(differences)
    self.assertTrue(differences <= size_bytes)
    with self.assertRaises(ValueError):
      unit_function_metadata(changed, self.assembly, ['first', 'second'])

  def test_single_function_acceptance_is_unchanged(self):
    with self.assertRaisesRegex(ValueError, 'exactly one complete'):
      function_metadata(self.binary, self.assembly)

  def test_names_boundaries_and_alignment_are_required(self):
    for names in ([], ['first'], ['first', 'first'], ['second', 'first'],
                  ['first', 'missing'], ['first', 'second', 'extra'], ['first', '../second']):
      with self.subTest(names=names), self.assertRaises(ValueError):
        unit_function_metadata(self.binary, self.assembly, names)
    for assembly in (self.assembly.replace('.end first', ''),
                     self.assembly.replace('.end first', '.end second'),
                     self.assembly.replace('.align 2', '.align 3'),
                     self.assembly + '.ent extra\n.end extra\n'):
      with self.subTest(assembly=assembly), self.assertRaises(ValueError):
        unit_function_metadata(self.binary, assembly, ['first', 'second'])

  def test_wrong_section_duplicate_offsets_and_hidden_prefix_are_rejected(self):
    elf = ELFFile(io.BytesIO(self.binary))
    symbols = elf.get_section_by_name('.symtab')
    indices = {symbol.name: index for index, symbol in enumerate(symbols.iter_symbols())}
    def edit(name, field, value):
      result = bytearray(self.binary)
      offset = symbols['sh_offset'] + indices[name] * symbols['sh_entsize']
      struct.pack_into('>I' if field in (4, 8) else '>H', result, offset + field, value)
      return bytes(result)
    for binary in (edit('first', 4, 4), edit('second', 4, 0), edit('second', 4, 18),
                   edit('second', 4, 36), edit('first', 8, 4), edit('second', 14, 0)):
      with self.subTest(binary=binary), self.assertRaises(ValueError):
        unit_function_metadata(binary, self.assembly, ['first', 'second'])


if __name__ == '__main__':
  unittest.main()
