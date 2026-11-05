import io
from pathlib import Path
import struct
import subprocess
import sys
import tempfile
import unittest

from elftools.elf.elffile import ELFFile

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools'))

from sn64 import ASSEMBLER, ROOT, function_metadata


class Sn64MetadataTest(unittest.TestCase):
  def test_float_then_double_literal_alignment(self):
    scratch = ROOT / '.wiswa-ci/tmp'
    scratch.mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory(dir=scratch) as directory:
      source = Path(directory) / 'literals.s'
      link_object = Path(directory) / 'literals.lnk'
      output = Path(directory) / 'literals.o'
      source.write_bytes(b'.text\r\nli.s $f2,3.0\r\nli.d $f4,0.125\r\njr $31\r\nnop\r\n')
      subprocess.run([str(ROOT / '.wiswa-ci/toolchains/host/wibo-1.2.0'),
                      str(ASSEMBLER), '-mips3', '-mfp64', '-G0',
                      '-o', str(link_object), str(source)], check=True,
                     stdout=subprocess.DEVNULL)
      subprocess.run([str(ROOT / '.wiswa-ci/toolchains/psyq-parser-probe/psyq-obj-parser'),
                      str(link_object), '-o', str(output), '-b', '-n'], check=True,
                     stdout=subprocess.DEVNULL)
      with output.open('rb') as stream:
        elf = ELFFile(stream)
        self.assertEqual(elf.get_section_by_name('.rdata').data(),
                         struct.pack('>f4xd', 3.0, 0.125))

  def test_function_metadata_preserves_code_and_relocations(self):
    scratch = ROOT / '.wiswa-ci/tmp'
    scratch.mkdir(parents=True, exist_ok=True)
    assembly = ('.text\n.set noreorder\n.globl sample\n.ent sample\nsample:\n'
                ' jal external\n nop\n jr $31\n nop\n.end sample\n')
    with tempfile.TemporaryDirectory(dir=scratch) as directory:
      source = Path(directory) / 'sample.s'
      output = Path(directory) / 'sample.o'
      source.write_text(assembly.replace('.ent sample\n', '.type sample,@function\n')
                        .replace('.end sample\n', ''))
      subprocess.run([str(ROOT / '.wiswa-ci/toolchains/gcc-2.7.2/as'), '-mips2',
                      str(source), '-o', str(output)], check=True)
      original = output.read_bytes()
      elf = ELFFile(io.BytesIO(original))
      changed = function_metadata(original, assembly)
      updated = ELFFile(io.BytesIO(changed))
      function = updated.get_section_by_name('.symtab').get_symbol_by_name('sample')[0]
      self.assertEqual(function['st_info']['type'], 'STT_FUNC')
      self.assertEqual(function['st_size'], elf.get_section_by_name('.text')['sh_size'])
      for section in elf.iter_sections():
        if section.name != '.symtab' and section['sh_type'] != 'SHT_NOBITS':
          self.assertEqual(section.data(), updated.get_section_by_name(section.name).data())
      self.assertEqual(updated.get_section_by_name('.rel.text').data(),
                       elf.get_section_by_name('.rel.text').data())
      with self.assertRaisesRegex(ValueError, 'sole unsized function'):
        function_metadata(changed, assembly)
      for invalid in (assembly.replace('.end sample', ''),
                      assembly + '.ent another\n.end another\n'):
        with self.assertRaisesRegex(ValueError, 'exactly one complete'):
          function_metadata(original, invalid)


if __name__ == '__main__':
  unittest.main()
