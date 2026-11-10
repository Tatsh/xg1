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
from ido_symbols import unit_extents
from match import compare, function_bytes, function_link_script


class IdoExactMatchingTest(unittest.TestCase):
  def test_private_procedures_require_complete_layout_and_exact_linked_bytes(self):
    scratch = ROOT / '.wiswa-ci/tmp'
    scratch.mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory(dir=scratch) as directory:
      directory = Path(directory)
      source = directory / 'private.c'
      obj = directory / 'private.o'
      source.write_text(
          'extern int external(int);\n'
          'static int helper(int);\n'
          'int public(int value) { return helper(value) + helper(value + 1); }\n'
          'static int helper(int value) { return external(value) + 3; }\n')
      subprocess.run([str(ROOT / '.wiswa-ci/toolchains/ido-5.3/cc'), '-non_shared', '-G0',
                      '-mips2', '-O1', '-c', str(source), '-o', str(obj)],
                     env={**os.environ, 'TMPDIR': str(directory)}, check=True)
      binary = obj.read_bytes()
      extents = unit_extents(ELFFile(io.BytesIO(binary)))
      self.assertEqual(set(extents), {'public', 'helper'})
      base = 0x80010000
      entries = {name: hex(base + start) for name, (start, _) in extents.items()}
      functions = [{'name': 'external', 'symbol': 'external', 'address': 0x80020000}]
      text = ELFFile(io.BytesIO(binary)).get_section_by_name('.text').data()
      for name, address in entries.items():
        start, size = extents[name]
        with self.subTest(name=name):
          self.assertEqual(function_bytes(binary, name, size), text[start:start + size])
          with self.assertRaisesRegex(ValueError, 'procedure extent'):
            function_bytes(binary, name, size + 4)
          script = directory / (name + '.ld')
          linked = directory / (name + '.elf')
          script.write_text(function_link_script(binary, entries, name, functions))
          subprocess.run([str(ROOT / '.wiswa-ci/toolchains/bin/mips-ld'), '-T', str(script),
                          str(obj), '-o', str(linked)], check=True)
          output = linked.read_bytes()
          actual = function_bytes(output, name, size, int(address, 0), original_object=binary)
          self.assertEqual(len(actual), size)
          with self.assertRaisesRegex(ValueError, 'linked address'):
            function_bytes(output, name, size, int(address, 0) + 4, original_object=binary)
          elf = ELFFile(io.BytesIO(output))
          section = elf.get_section_by_name('.text')
          self.assertEqual(section['sh_addr'], base)
          self.assertEqual(actual, section.data()[start:start + size])
          damaged = bytearray(output)
          damaged[section['sh_offset'] + start + size - 1] ^= 1
          with self.assertRaisesRegex(ValueError, 'byte mismatch'):
            compare(function_bytes(bytes(damaged), name, size, int(address, 0),
                                   original_object=binary), actual, name)
          table = elf.get_section_by_name('.symtab')
          for index, symbol in enumerate(table.iter_symbols()):
            if symbol.name == 'helper':
              damaged = bytearray(output)
              struct.pack_into('>I', damaged, table['sh_offset'] + index * 16 + 4,
                               int(entries['helper'], 0) + 4)
              with self.assertRaisesRegex(ValueError, 'linked symbol'):
                function_bytes(bytes(damaged), name, size, int(address, 0),
                               original_object=binary)
              break
          else:
            self.fail('Linked private symbol is absent')
      with self.assertRaisesRegex(ValueError, 'every compilation-unit procedure'):
        function_link_script(binary, {'public': entries['public']}, 'public', functions)
      wrong = {**entries, 'helper': hex(int(entries['helper'], 0) + 4)}
      with self.assertRaisesRegex(ValueError, 'compilation-unit layout'):
        function_link_script(binary, wrong, 'public', functions)


if __name__ == '__main__':
  unittest.main()
