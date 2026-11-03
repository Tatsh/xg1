import json
import sys
from pathlib import Path
import tempfile
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools'))

from match import build_objects, compare
from reference import BASE, ROOT, query
from split import make_segments


class MatchingToolsTest(unittest.TestCase):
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
