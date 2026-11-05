import importlib.util
from pathlib import Path
import tempfile
import unittest
from unittest.mock import patch

ROOT = Path(__file__).resolve().parents[1]
SPEC = importlib.util.spec_from_file_location(
    'progress_report', ROOT / '.wiswa-ci/progress/progress.py')
progress = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(progress)


class ProgressReportTest(unittest.TestCase):
  def setUp(self):
    self.address = 0x80050000
    self.inventory = [
        {'name': 'first', 'symbol': 'first', 'address': self.address, 'size': 4},
        {'name': 'second', 'symbol': 'second', 'address': self.address + 4, 'size': 8},
    ]
    self.metadata = {
        item['address']: {**item, 'prototype': f'void {item["name"]}(void)', 'xrefs': 2}
        for item in self.inventory
    }
    self.matched = [{**self.inventory[0], 'source': 'src/common/first.c'}]
    self.manifest = {'src/common/first.c': {'first': hex(self.address)}}

  def test_complete_scan_preserves_unmeasured_routines(self):
    matched = progress.validate(self.inventory, self.matched, self.manifest, self.metadata)
    scratch = ROOT / '.wiswa-ci/tmp'
    scratch.mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory(dir=scratch) as directory:
      root = Path(directory)
      with patch.object(progress, 'ROOT', root):
        progress.render(self.inventory, matched, self.metadata)
      summary = (root / 'PROGRESS.md').read_text()
      part = (root / 'progress/n64-usa-80050000.md').read_text()
      self.assertIn('1/2 (50.00%)', summary)
      self.assertIn('4/12 (33.33%)', summary)
      self.assertIn('❔ Unmeasured', part)
      self.assertIn('🟢 4/4 (100.00%)', part)
      self.assertLess(part.index('`second`'), part.index('`first`'))
      self.assertTrue(summary.startswith('# Progress\n'))
      self.assertIn('## All releases', summary)
      self.assertIn('### By component', summary)
      self.assertIn('](progress/n64-usa-80050000.md)', summary)
      self.assertIn('[Report summary](../PROGRESS.md)', part)
      self.assertIn('](../PROGRESS.md)', (root / 'progress/README.md').read_text())

  def test_duplicate_and_omitted_matching_results_fail(self):
    with self.assertRaisesRegex(ValueError, 'Duplicate'):
      progress.validate(self.inventory, self.matched * 2, self.manifest, self.metadata)
    with self.assertRaisesRegex(ValueError, 'omit manifest'):
      progress.validate(self.inventory, [], self.manifest, self.metadata)

  def test_stale_metadata_and_matching_sizes_fail(self):
    self.metadata[self.address]['size'] = 8
    with self.assertRaisesRegex(ValueError, 'identity or boundary'):
      progress.validate(self.inventory, self.matched, self.manifest, self.metadata)
    self.metadata[self.address]['size'] = 4
    self.matched[0]['size'] = 8
    with self.assertRaisesRegex(ValueError, 'reference function'):
      progress.validate(self.inventory, self.matched, self.manifest, self.metadata)

  def test_export_requires_complete_unique_function_rows(self):
    row = 'XG1_PROGRESS\tfirst\t80050000\t4\t2\tvoid first(void)\n'
    result = progress.parse_export(row + 'XG1_PROGRESS_DONE\t1\n')
    self.assertEqual(result[self.address]['xrefs'], 2)
    with self.assertRaisesRegex(ValueError, 'Incomplete'):
      progress.parse_export(row)
    with self.assertRaisesRegex(ValueError, 'Duplicate'):
      progress.parse_export(row * 2 + 'XG1_PROGRESS_DONE\t2\n')

  def test_duplicate_manifest_keys_fail(self):
    with self.assertRaisesRegex(ValueError, 'Duplicate JSON key'):
      progress.json.loads('{"first":1,"first":2}', object_pairs_hook=progress.unique)


if __name__ == '__main__':
  unittest.main()
