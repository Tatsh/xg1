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
sys.path.insert(0, str(ROOT / 'tools'))
from match import draft_functions, is_draft_source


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


def validate_drafts(inventory, matched, manifest):
  functions = {item['address']: item for item in inventory}
  drafts = {}
  for source, entry in manifest.items():
    if not is_draft_source(source):
      raise ValueError('Draft implementation requires a source in a platform or shared draft directory')
    for name, text_address in draft_functions(entry).items():
      address = int(text_address, 0)
      if address in drafts or address in matched:
        raise ValueError('Duplicate implemented function address')
      if address not in functions or name not in (
          functions[address]['name'], functions[address]['symbol']):
        raise ValueError('Draft identity differs from the ROM inventory')
      drafts[address] = {'function': name, 'address': text_address, 'source': source}
  return drafts


def ratio(count, total):
  return f'{count:,}/{total:,} ({count / total * 100:.2f}%)'


def render(inventory, matched, metadata, drafts):
  directory = ROOT / 'progress'
  directory.mkdir(exist_ok=True)
  blocks = defaultdict(list)
  for item in inventory:
    blocks[item['address'] // BLOCK * BLOCK].append(item)
  implemented = set(matched) | set(drafts)
  summary = [
      '# Progress', '',
      'The USA release is reconstructed from disassembly with GCC 2.7.2, IDO 5.3, and',
      'GNU assembler 2.9.5.',
      'A green routine matches every original byte after linking all references to verified',
      'addresses. Relocations and register differences are never masked. Routines without',
      'exact matches contribute zero verified bytes.', '',
      'Implemented functions include exact matches and partial C drafts listed in',
      '`tools/drafts.json`. Drafts remain unfinished and contribute only to implementation',
      'counts, never exact-match totals or verified code bytes.', '',
      'Counts cover the current function inventory, including SDK routines. The inventory does',
      'not prove that every routine in the ROM has been identified. Matching code bytes count',
      'complete matched routines against the total length of inventoried routines.', '',
      'Regenerate with the XG1 Ghidra program open on port 8090. The script runs the complete',
      'byte matcher before reading current signatures and reference counts. Decompiler output',
      'is never requested.', '',
      '```shell', '.sbclaude-venv/bin/python .wiswa-ci/progress/progress.py', '```', '',
      '## All releases', '',
      *table(['Release', 'Compiler', 'Implemented functions', 'Matching functions', 'C drafts',
              'Not implemented', 'Matching code bytes'], [[
          'Nintendo 64 USA', 'GCC 2.7.2 / IDO 5.3 / GNU as 2.9.5',
          ratio(len(implemented), len(inventory)), ratio(len(matched), len(inventory)),
          len(drafts), len(inventory) - len(implemented),
          ratio(sum(item['size'] for item in matched.values()),
                sum(item['size'] for item in inventory))]]), '',
      '## Nintendo 64', '',
      *table(['Measure', 'Count'], [
          ['Functions in the USA inventory', f'{len(inventory):,}'],
          ['Implemented functions', ratio(len(implemented), len(inventory))],
          ['Matching functions', ratio(len(matched), len(inventory))],
          ['Partial C drafts', f'{len(drafts):,}'],
          ['Not implemented', f'{len(inventory) - len(implemented):,}']]), '',
      '### By component', '',
      'Components below follow source locations. Unimplemented routines are not assigned',
      'a component from provisional function identifiers.', '',
  ]
  groups = [('Shared game code', 'src/common/', False),
            ('N64 game/platform', 'src/n64/', False),
            ('SDK (shared)', 'src/common/libultra/', True),
            ('SDK (N64)', 'src/n64/libultra/', True)]
  def component(item, prefix, sdk):
    return item['source'].startswith(prefix) and (sdk or '/libultra/' not in item['source'])
  summary += table(['Component', 'Implemented functions', 'Matching functions',
                    'Matching code bytes'], [
      [label, f'{sum(component(item, prefix, sdk) for item in matched.values()):,}',
       f'{sum(component(item, prefix, sdk) for item in matched.values()):,}',
       f'{sum(item["size"] for item in matched.values() if component(item, prefix, sdk)):,}']
      for label, prefix, sdk in groups] + [['Partial C drafts', f'{len(drafts):,}', '0', '0']])
  summary += ['', '## Parts', '',
              'Each part lists routines in a 64 KiB USA address block.', '']
  parts = []
  paths = []
  for block, functions in sorted(blocks.items()):
    filename = f'n64-usa-{block:08x}.md'
    selected = [item for item in functions if item['address'] in matched]
    implemented_count = sum(item['address'] in implemented for item in functions)
    draft_count = sum(item['address'] in drafts for item in functions)
    parts.append([f'[{filename}](progress/{filename})',
                  f'`0x{block:08x}` to `0x{block + BLOCK:08x}`',
                  ratio(implemented_count, len(functions)),
                  ratio(len(selected), len(functions)),
                  ratio(sum(item['size'] for item in selected),
                        sum(item['size'] for item in functions))])
    lines = [f'# Nintendo 64 USA code from 0x{block:08x} to 0x{block + BLOCK:08x}', '',
             f'C implementations cover {ratio(implemented_count, len(functions))} routines,',
             f'including {draft_count} partial C drafts.', '',
             f'{len(selected)} of {len(functions)} routines match every original byte.', '',
             'Unimplemented routines appear first, followed by C drafts and exact matches.',
             'Each group follows ascending size and address.',
             'Ghidra signatures are preliminary metadata.', '',
             '[Report summary](../PROGRESS.md)', '']
    rows = []
    for item in sorted(functions, key=lambda f: (2 if f['address'] in matched else
                                                1 if f['address'] in drafts else 0,
                                                f['size'], f['address'])):
      address = item['address']
      info = metadata[address]
      result = matched.get(address)
      draft = drafts.get(address)
      source = result['source'] if result else draft['source'] if draft else None
      rows.append([f'`{item["name"]}`',
                   f'🟢 {item["size"]}/{item["size"]} (100.00%)' if result else
                   '🟡 C draft' if draft else '❔ Unmeasured',
                   info['xrefs'], item['size'], f'`0x{address:08x}`',
                   f'`{info["prototype"]}`',
                   f'[{source}](../{source})' if source else 'Pending'])
    lines += table(['Function', 'USA match', 'References', 'Length', 'USA address',
                    'Signature', 'Source'], rows)
    path = directory / filename
    path.write_text('\n'.join(lines) + '\n')
    paths.append(path)
  summary += table(['Part', 'Address range', 'Implemented functions', 'Matching functions',
                    'Matching code bytes'], parts)
  index = directory / 'README.md'
  index.write_text('# Progress reports\n\n[Matching progress](../PROGRESS.md) lists implementation\n'
                   'and exact-match totals for the USA ROM, components, and detailed routine tables.\n')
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
  drafts = validate_drafts(inventory, matched, load(ROOT / 'tools/drafts.json'))
  paths = render(inventory, matched, metadata, drafts)
  subprocess.run(['yarn', 'prettier', '--write', *map(str, paths)], cwd=ROOT, check=True)
  print(f'{len(matched) + len(drafts)}/{len(inventory)} functions implemented; '
        f'{len(matched)}/{len(inventory)} exact matches; report in PROGRESS.md')


if __name__ == '__main__':
  main()
