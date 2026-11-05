"""Generate the Extreme-G USA matching report from verified bytes and Ghidra metadata."""

from collections import defaultdict
import json
from pathlib import Path
import subprocess
import sys
from urllib.parse import urlencode
from urllib.request import Request, urlopen

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
PROGRAM = 'extreme-g.extended.z64'
BLOCK = 0x10000


def unique(pairs):
  result = {}
  for key, value in pairs:
    if key in result:
      raise ValueError(f'Duplicate JSON key {key}')
    result[key] = value
  return result


def load(path):
  return json.loads(path.read_text(), object_pairs_hook=unique)


def parse_export(text):
  functions = {}
  count = None
  for line in text.splitlines():
    if line.startswith('XG1_PROGRESS_DONE\t'):
      if count is not None:
        raise ValueError('Repeated Ghidra export completion marker')
      count = int(line.split('\t')[1])
    elif line.startswith('XG1_PROGRESS\t'):
      _, name, address, size, xrefs, prototype = line.split('\t')
      address = int(address, 16)
      if address in functions:
        raise ValueError('Duplicate Ghidra entry address')
      functions[address] = {'name': name, 'size': int(size), 'xrefs': int(xrefs),
                            'prototype': prototype}
  if count is None or count != len(functions) or not functions:
    raise ValueError('Incomplete Ghidra function export')
  return functions


def export():
  request = Request('http://127.0.0.1:8090/run_script_inline?' +
                    urlencode({'program': PROGRAM}),
                    data=json.dumps({'code': (HERE / 'ExportFunctionTable.java').read_text()})
                        .encode(), headers={'Content-Type': 'application/json'})
  with urlopen(request, timeout=60) as response:
    text = response.read().decode()
  (HERE / 'ghidra-export.log').write_text(text)
  try:
    parsed = json.loads(text)
    if isinstance(parsed, dict):
      text = parsed.get('output', parsed.get('result', text))
  except ValueError:
    pass
  return parse_export(text)


def validate(inventory, matched, manifest, metadata):
  functions = {item['address']: item for item in inventory}
  if len(functions) != len(inventory) or not functions:
    raise ValueError('Empty inventory or duplicate function address')
  if set(functions) != set(metadata):
    raise ValueError('Ghidra entries differ from the reference inventory; refresh the capture')
  for address, item in functions.items():
    if metadata[address]['name'] != item['name'] or metadata[address]['size'] != item['size']:
      raise ValueError(f'Ghidra identity or boundary differs at {address:#x}')
  entries = {(source, name, int(address, 0))
             for source, names in manifest.items() for name, address in names.items()}
  measured = set()
  for item in matched:
    address = item['address']
    if address in measured or address not in functions:
      raise ValueError('Duplicate or unlisted matching result')
    expected = functions[address]
    if item['size'] != expected['size'] or item['name'] not in (
        expected['name'], expected['symbol']):
      raise ValueError('Matching result differs from the reference function')
    key = (item['source'], item['name'], address)
    if key not in entries:
      raise ValueError('Matching result is absent from the source manifest')
    entries.remove(key)
    measured.add(address)
  if entries:
    raise ValueError('Matching results omit manifest entries')
  return {item['address']: item for item in matched}


def table(headers, rows):
  return ['| ' + ' | '.join(headers) + ' |',
          '| ' + ' | '.join('---' for _ in headers) + ' |',
          *['| ' + ' | '.join(str(cell).replace('|', '\\|') for cell in row) + ' |'
            for row in rows]]


def ratio(count, total):
  return f'{count:,}/{total:,} ({count / total * 100:.2f}%)'


def render(inventory, matched, metadata):
  directory = ROOT / 'progress'
  directory.mkdir(exist_ok=True)
  blocks = defaultdict(list)
  for item in inventory:
    blocks[item['address'] // BLOCK * BLOCK].append(item)
  summary = [
      '# Progress', '',
      'The USA release is reconstructed from disassembly with GCC 2.7.2 and IDO 5.3.',
      'A green routine matches every original byte after linking all references to verified',
      'addresses. Relocations and register differences are never masked. Unmeasured routines',
      'contribute zero verified bytes. Partial candidate matches are not counted.', '',
      'Counts cover the current function inventory, including SDK routines. The inventory does',
      'not prove that every routine in the ROM has been identified. Matching code bytes count',
      'complete matched routines against the total length of inventoried routines.', '',
      'Regenerate with the XG1 Ghidra program open on port 8090. The script runs the complete',
      'byte matcher before reading current signatures and reference counts. Decompiler output',
      'is never requested.', '',
      '```shell', '.sbclaude-venv/bin/python .wiswa-ci/progress/progress.py', '```', '',
      '## All releases', '',
      *table(['Release', 'Compiler', 'Matching functions', 'Unmeasured functions',
              'Matching code bytes'], [[
          'Nintendo 64 USA', 'GCC 2.7.2 / IDO 5.3',
          ratio(len(matched), len(inventory)), len(inventory) - len(matched),
          ratio(sum(item['size'] for item in matched.values()),
                sum(item['size'] for item in inventory))]]), '',
      '## Nintendo 64', '',
      *table(['Measure', 'Count'], [
          ['Functions in the USA inventory', f'{len(inventory):,}'],
          ['Matching functions', f'{len(matched):,}'],
          ['Unmeasured functions', f'{len(inventory) - len(matched):,}']]), '',
      '### By component', '',
      'Components below follow accepted source locations. Unmeasured routines are not assigned',
      'a component from provisional function identifiers.', '',
  ]
  groups = [('Game code', 'src/common/'), ('N64 platform', 'src/n64/'),
            ('SDK (libultra)', 'src/libultra/')]
  summary += table(['Component', 'Matching functions', 'Matching code bytes'], [
      [label, f'{sum(item["source"].startswith(prefix) for item in matched.values()):,}',
       f'{sum(item["size"] for item in matched.values() if item["source"].startswith(prefix)):,}']
      for label, prefix in groups])
  summary += ['', '## Parts', '',
              'Each part lists routines in a 64 KiB USA address block.', '']
  parts = []
  paths = []
  for block, functions in sorted(blocks.items()):
    filename = f'n64-usa-{block:08x}.md'
    selected = [item for item in functions if item['address'] in matched]
    parts.append([f'[{filename}](progress/{filename})',
                  f'`0x{block:08x}` to `0x{block + BLOCK:08x}`',
                  ratio(len(selected), len(functions)),
                  ratio(sum(item['size'] for item in selected),
                        sum(item['size'] for item in functions))])
    lines = [f'# Nintendo 64 USA code from 0x{block:08x} to 0x{block + BLOCK:08x}', '',
             f'{len(selected)} of {len(functions)} routines match every original byte.', '',
             'Unmeasured routines appear first, followed by exact matches. Each group follows',
             'ascending size and address. Ghidra signatures are preliminary metadata.', '',
             '[Report summary](../PROGRESS.md)', '']
    rows = []
    for item in sorted(functions, key=lambda f: (f['address'] in matched,
                                                f['size'], f['address'])):
      address = item['address']
      info = metadata[address]
      result = matched.get(address)
      rows.append([f'`{item["name"]}`',
                   f'🟢 {item["size"]}/{item["size"]} (100.00%)' if result else '❔ Unmeasured',
                   info['xrefs'], item['size'], f'`0x{address:08x}`',
                   f'`{info["prototype"]}`',
                   f'[{result["source"]}](../{result["source"]})' if result else 'Pending'])
    lines += table(['Function', 'USA match', 'References', 'Length', 'USA address',
                    'Signature', 'Source'], rows)
    path = directory / filename
    path.write_text('\n'.join(lines) + '\n')
    paths.append(path)
  summary += table(['Part', 'Address range', 'Matching functions', 'Matching code bytes'], parts)
  index = directory / 'README.md'
  index.write_text('# Progress reports\n\n[Matching progress](../PROGRESS.md) lists USA totals, '
                   'components, and detailed routine tables.\n')
  progress = ROOT / 'PROGRESS.md'
  progress.write_text('\n'.join(summary) + '\n')
  return [index, progress, *paths]


def main():
  with (HERE / 'matching.log').open('w') as log:
    subprocess.run([sys.executable, str(ROOT / 'tools/match.py')], cwd=ROOT,
                   stdout=log, stderr=subprocess.STDOUT, check=True)
  inventory = load(ROOT / '.wiswa-ci/reference/functions.json')
  metadata = export()
  matched = validate(inventory, load(ROOT / '.wiswa-ci/matching/report.json'),
                     load(ROOT / 'tools/matching.json'), metadata)
  paths = render(inventory, matched, metadata)
  subprocess.run(['yarn', 'prettier', '--write', *map(str, paths)], cwd=ROOT, check=True)
  print(f'{len(matched)}/{len(inventory)} functions match; report in PROGRESS.md')


if __name__ == '__main__':
  main()
