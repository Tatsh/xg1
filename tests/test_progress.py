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
  def test_shared_platform_and_sdk_draft_roots(self):
    for root in ('src/common/drafts/', 'src/n64/drafts/',
                 'src/common/libultra/drafts/', 'src/n64/libultra/drafts/'):
      source = root + 'second.c'
      drafts = progress.validate_drafts(self.inventory, {}, {
          source: {'function': 'second', 'address': hex(self.address + 4)}})
      self.assertEqual(drafts[self.address + 4]['source'], source)
    for source in ('src/drafts/second.c', 'src/libultra/drafts/second.c'):
      with self.assertRaises(ValueError):
        progress.validate_drafts(self.inventory, {}, {
            source: {'function': 'second', 'address': hex(self.address + 4)}})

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
        progress.render(self.inventory, matched, self.metadata, {})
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

  def test_implementation_counts_include_drafts_without_adding_exact_bytes(self):
    inventory = self.inventory + [
        {'name': 'third', 'symbol': 'third', 'address': self.address + 12, 'size': 12},
        {'name': 'fourth', 'symbol': 'fourth', 'address': self.address + 0x10000, 'size': 16},
    ]
    metadata = {item['address']: {**item, 'prototype': 'void routine(void)', 'xrefs': 0}
                for item in inventory}
    matched = progress.validate(inventory, self.matched, self.manifest, metadata)
    manifest = {
        'src/n64/drafts/second.c': {'address': hex(self.address + 4), 'function': 'second'},
        'src/n64/drafts/fourth.c': {'address': hex(self.address + 0x10000), 'function': 'fourth'},
    }
    drafts = progress.validate_drafts(inventory, matched, manifest)
    scratch = ROOT / '.wiswa-ci/tmp'
    scratch.mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory(dir=scratch) as directory:
      root = Path(directory)
      with patch.object(progress, 'ROOT', root):
        progress.render(inventory, matched, metadata, drafts)
      summary = (root / 'PROGRESS.md').read_text()
      part = (root / 'progress/n64-usa-80050000.md').read_text()
      other = (root / 'progress/n64-usa-80060000.md').read_text()
      self.assertIn('Implemented functions', summary)
      self.assertIn('3/4 (75.00%)', summary)
      self.assertIn('1/4 (25.00%)', summary)
      self.assertIn('4/40 (10.00%)', summary)
      self.assertIn('2/3 (66.67%) routines', part)
      self.assertIn('1 of 3 routines match every original byte.', part)
      self.assertIn('1/1 (100.00%) routines', other)
      self.assertIn('0 of 1 routines match every original byte.', other)
      self.assertIn('🟡 C draft', part)
      self.assertIn('[src/n64/drafts/second.c](../src/n64/drafts/second.c)', part)
      self.assertLess(part.index('`third`'), part.index('`second`'))
      self.assertLess(part.index('`second`'), part.index('`first`'))

  def test_duplicate_stale_and_overlapping_drafts_fail(self):
    matched = progress.validate(self.inventory, self.matched, self.manifest, self.metadata)
    entry = {'address': hex(self.address + 4), 'function': 'second'}
    with self.assertRaisesRegex(ValueError, 'Duplicate'):
      progress.validate_drafts(self.inventory, matched, {
          'src/n64/drafts/second.c': entry, 'src/n64/drafts/duplicate.c': entry})
    with self.assertRaisesRegex(ValueError, 'Duplicate'):
      progress.validate_drafts(self.inventory, matched, {
          'src/n64/drafts/first.c': {'address': hex(self.address), 'function': 'first'}})
    with self.assertRaisesRegex(ValueError, 'identity'):
      progress.validate_drafts(self.inventory, matched, {
          'src/n64/drafts/second.c': {**entry, 'function': 'wrong'}})
    with self.assertRaisesRegex(ValueError, 'identity'):
      progress.validate_drafts(self.inventory, matched, {
          'src/n64/drafts/second.c': {**entry, 'address': hex(self.address + 8)}})
    with self.assertRaisesRegex(ValueError, 'requires a source'):
      progress.validate_drafts(self.inventory, matched, {'src/common/second.c': entry})

  def test_compilation_unit_counts_each_function_without_exact_bytes(self):
    drafts = progress.validate_drafts(self.inventory, {}, {
        'src/n64/drafts/unit.c': {'functions': {
            'first': hex(self.address), 'second': hex(self.address + 4)}}})
    self.assertEqual(set(drafts), {self.address, self.address + 4})
    self.assertEqual(drafts[self.address]['function'], 'first')
    self.assertEqual(drafts[self.address + 4]['function'], 'second')
    with self.assertRaisesRegex(ValueError, 'Duplicate'):
      progress.validate_drafts(self.inventory, {}, {
          'src/n64/drafts/unit.c': {'functions': {
              'first': hex(self.address), 'second': hex(self.address)}}})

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
