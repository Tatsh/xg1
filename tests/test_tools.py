import json
import subprocess
import sys
from pathlib import Path
import tempfile
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools'))

from match import build_objects, classified_sources, compare, function_bytes, function_link_script
from reference import BASE, ROOT, query
from split import make_segments


class MatchingToolsTest(unittest.TestCase):
  def test_shared_platform_and_sdk_draft_roots(self):
    for root in ('src/common/drafts/', 'src/n64/drafts/',
                 'src/common/libultra/drafts/', 'src/n64/libultra/drafts/'):
      source = root + 'pending.c'
      drafts = {source: {'function': 'Pending', 'address': '0x80002000'}}
      self.assertEqual(classified_sources({}, drafts), {source})
    for source in ('src/drafts/pending.c', 'src/libultra/drafts/pending.c',
                   'src/n64/pending.c', 'src/common/pending.c'):
      with self.assertRaises(ValueError):
        classified_sources({}, {source: {'function': 'Pending', 'address': '0x80002000'}})

  def test_drafts_remain_separate_from_exact_sources(self):
    exact = {'src/common/exact.c': {'Exact': '0x80001000'}}
    drafts = {'src/n64/drafts/pending.c': {'function': 'Pending', 'address': '0x80002000'}}
    self.assertEqual(classified_sources(exact, drafts), set(exact) | set(drafts))
    for invalid in (
        {'src/common/exact.c': {'function': 'Pending', 'address': '0x80002000'}},
        {'src/n64/drafts/pending.c': {'function': 'Exact', 'address': '0x80002000'}},
        {'src/n64/drafts/pending.c': {'function': 'Pending', 'address': '0x80001000'}},
        {'src/common/pending.c': {'function': 'Pending', 'address': '0x80002000'}},
    ):
      with self.assertRaises(ValueError):
        classified_sources(exact, invalid)

  def test_function_placement_resolves_local_jumps_and_external_calls(self):
    assembler = ROOT / '.wiswa-ci/toolchains/gcc-2.7.2/as'
    linker = ROOT / '.wiswa-ci/toolchains/bin/mips-ld'
    scratch = ROOT / '.wiswa-ci/tmp'
    scratch.mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory(dir=scratch) as directory:
      directory = Path(directory)
      assembly = directory / 'placement.s'
      assembly.write_text(
          '.text\n.set noreorder\n.globl first\n.globl second\n'
          '.type first,@function\n.ent first\nfirst:\n'
          ' jal external\n nop\n j first\n nop\n.end first\n.size first,.-first\n'
          '.type second,@function\n.ent second\nsecond:\n'
          ' jr $31\n nop\n.end second\n.size second,.-second\n')
      obj = directory / 'placement.o'
      subprocess.run([str(assembler), '-mips2', str(assembly), '-o', str(obj)], check=True)
      binary = obj.read_bytes()
      entries = {'first': '0x80001000', 'second': '0x80002000'}
      functions = [{'symbol': name, 'address': int(address, 0)}
                   for name, address in entries.items()]
      functions.append({'symbol': 'external', 'address': 0x80003000})
      expected = {'first': bytes.fromhex('0c000c00000000000800040000000000'),
                  'second': bytes.fromhex('03e0000800000000')}
      for name, address in entries.items():
        script = directory / (name + '.ld')
        script.write_text(function_link_script(binary, entries, name, functions))
        executable = directory / (name + '.elf')
        subprocess.run([str(linker), '-T', str(script), str(obj), '-o', str(executable)],
                       check=True)
        size = len(expected[name])
        function_bytes(binary, name, size)
        self.assertEqual(function_bytes(executable.read_bytes(), name, size, int(address, 0)),
                         expected[name])
        with self.assertRaisesRegex(ValueError, 'linked address differs'):
          function_bytes(executable.read_bytes(), name, size, int(address, 0) + 4)
      with self.assertRaisesRegex(ValueError, 'every compiled function'):
        function_link_script(binary, {'first': entries['first']}, 'first', functions)
      assembly.write_text(assembly.read_text().replace('jal external', 'jal second'))
      subprocess.run([str(assembler), '-mips2', str(assembly), '-o', str(obj)], check=True)
      with self.assertRaisesRegex(ValueError, 'section-relative jump crosses'):
        function_link_script(obj.read_bytes(), entries, 'first', functions)

  def test_compiler_outputs_reject_a_source_built_by_both_compilers(self):
    scratch = ROOT / '.wiswa-ci/tmp'
    scratch.mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory(dir=scratch) as directory:
      build = Path(directory)
      source = str(build / 'source.c')
      (build / 'compile_commands.json').write_text(json.dumps([{
          'file': source, 'directory': directory, 'command': 'gcc -c source.c -o source.o',
      }]))
      (build / 'ido-objects.json').write_text(json.dumps({source: str(build / 'ido.o')}))
      with self.assertRaisesRegex(ValueError, 'Duplicate compiler outputs'):
        build_objects(build)

  def test_canonical_duplicates_resolve_only_to_verified_targets(self):
    assembler = ROOT / '.wiswa-ci/toolchains/gcc-2.7.2/as'
    linker = ROOT / '.wiswa-ci/toolchains/bin/mips-ld'
    scratch = ROOT / '.wiswa-ci/tmp'
    scratch.mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory(dir=scratch) as directory:
      directory = Path(directory)
      assembly = directory / 'canonical.s'
      assembly.write_text(
          '.text\n.set noreorder\n.globl caller\n.globl helper\n'
          '.type caller,@function\n.ent caller\ncaller:\n'
          ' jal external\n nop\n j caller\n nop\n.end caller\n.size caller,.-caller\n'
          '.type helper,@function\n.ent helper\nhelper:\n'
          ' jr $31\n nop\n.end helper\n.size helper,.-helper\n')
      obj = directory / 'canonical.o'
      subprocess.run([str(assembler), '-mips2', str(assembly), '-o', str(obj)], check=True)
      entries = {'caller': '0x80001000', 'helper': '0x80002000'}
      functions = [
          {'name': 'caller', 'symbol': 'caller_80001000', 'address': 0x80001000},
          {'name': 'caller', 'symbol': 'caller_80005000', 'address': 0x80005000},
          {'name': 'helper', 'symbol': 'helper_80002000', 'address': 0x80002000},
          {'name': 'helper', 'symbol': 'helper_80006000', 'address': 0x80006000},
          {'name': 'external', 'symbol': 'external_80003000', 'address': 0x80003000},
          {'name': 'external', 'symbol': 'external_80004000', 'address': 0x80004000},
      ]
      binary = obj.read_bytes()
      expected = bytes.fromhex('0c000c00000000000800040000000000')
      for address in ('0x80003000', '0x80004000'):
        bindings = {'external': address, 'helper': '0x80006000'}
        script = directory / 'canonical.ld'
        script.write_text(function_link_script(binary, entries, 'caller', functions, bindings))
        executable = directory / 'canonical.elf'
        subprocess.run([str(linker), '-T', str(script), str(obj), '-o', str(executable)],
                       check=True)
        actual = function_bytes(executable.read_bytes(), 'caller', 16, 0x80001000)
        if address == '0x80003000':
          compare(actual, expected, 'caller')
        else:
          with self.assertRaisesRegex(ValueError, 'byte mismatch'):
            compare(actual, expected, 'caller')
        script.write_text(function_link_script(binary, entries, 'helper', functions, bindings))
        subprocess.run([str(linker), '-T', str(script), str(obj), '-o', str(executable)],
                       check=True)
        self.assertEqual(function_bytes(executable.read_bytes(), 'helper', 8, 0x80002000),
                         bytes.fromhex('03e0000800000000'))
      for bindings in ({'external': '0x80002000'}, {'misspelled': '0x80003000'}):
        with self.assertRaisesRegex(ValueError, 'inventory identity'):
          function_link_script(binary, entries, 'caller', functions, bindings)

  def test_comparison_rejects_each_changed_byte(self):
    expected = bytes(range(32))
    compare(expected, expected, 'same')
    for index in range(len(expected)):
      changed = bytearray(expected)
      changed[index] ^= 1
      with self.assertRaisesRegex(ValueError, 'byte mismatch'):
        compare(changed, expected, 'changed')
    for changed in (expected[:-1], expected + b'\0'):
      with self.assertRaisesRegex(ValueError, 'byte mismatch'):
        compare(changed, expected, 'length')

  def test_reference_tool_rejects_decompilation_and_writes(self):
    for endpoint in ('decompile_function', 'force_decompile', 'rename_function', 'save_program'):
      with self.assertRaisesRegex(ValueError, 'read-only'):
        query(endpoint)

  def test_split_preserves_data_between_functions(self):
    segments = make_segments([{'address': BASE + 4, 'size': 8}], 20)
    self.assertEqual(segments[0], [0, 'bin', 'data_000000'])
    self.assertEqual(segments[1]['start'], 4)
    self.assertEqual(segments[2], [12, 'bin', 'data_00000C'])
    self.assertEqual(segments[3], [20])

  def test_split_rejects_overlap_and_out_of_range_functions(self):
    for functions in (
        [{'address': BASE, 'size': 8}, {'address': BASE + 4, 'size': 8}],
        [{'address': BASE - 4, 'size': 8}],
        [{'address': BASE, 'size': 24}],
        [{'address': BASE, 'size': 0}],
    ):
      with self.assertRaisesRegex(ValueError, 'boundary'):
        make_segments(functions, 20)


if __name__ == '__main__':
  unittest.main()
