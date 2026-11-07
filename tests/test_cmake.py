import collections
import json
from pathlib import Path
import subprocess
import tempfile
import unittest


ROOT = Path(__file__).resolve().parents[1]


class DirectoryLibrariesTest(unittest.TestCase):
  def test_each_source_directory_builds_its_archive_without_duplicate_compilation(self):
    scratch = ROOT / '.wiswa-ci/tmp'
    scratch.mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory(dir=scratch) as temporary:
      build = Path(temporary)
      query = build / '.cmake/api/v1/query/codemodel-v2'
      query.parent.mkdir(parents=True)
      query.touch()
      subprocess.run(['cmake', '-S', str(ROOT), '-B', str(build)],
                     check=True, capture_output=True, text=True)
      reply = build / '.cmake/api/v1/reply'
      index = json.loads(next(reply.glob('index-*.json')).read_text())
      model = json.loads((reply / index['reply']['codemodel-v2']['jsonFile']).read_text())
      libraries = {}
      owners = collections.defaultdict(list)
      for reference in model['configurations'][0]['targets']:
        target = json.loads((reply / reference['jsonFile']).read_text())
        if target['type'] not in ('STATIC_LIBRARY', 'OBJECT_LIBRARY'):
          continue
        directory = (ROOT / target['paths']['source']).resolve()
        if target['type'] == 'STATIC_LIBRARY':
          self.assertNotIn(directory, libraries)
          libraries[directory] = target['name']
        for source in target['sources']:
          path = (ROOT / source['path']).resolve()
          if path.suffix == '.c':
            self.assertEqual(path.parent, directory)
            owners[path].append(target['name'])
      sources = set((ROOT / 'src').rglob('*.c'))
      self.assertEqual(set(libraries), {path.parent for path in sources})
      for directory in libraries:
        self.assertTrue((directory / 'CMakeLists.txt').is_file())
      cross_data = {ROOT / 'src/n64/racermodeldata.c', ROOT / 'src/n64/vehiclepreviewdata.c'}
      self.assertEqual(set(owners), sources - cross_data)
      self.assertTrue(all(len(targets) == 1 for targets in owners.values()))
