"""Compile reconstructed C and compare every function byte against the original code image."""

import hashlib
import io
import json
from pathlib import Path
import shlex
import subprocess

from elftools.elf.elffile import ELFFile

from reference import BASE, RAM_SHA256, ROOT


def compare(actual, expected, name):
  if actual != expected:
    difference = next((index for index, pair in enumerate(zip(actual, expected))
                       if pair[0] != pair[1]), min(len(actual), len(expected)))
    raise ValueError(f'{name}: byte mismatch at +{difference:#x}; '
                     f'compiled {actual.hex()}, expected {expected.hex()}')


def function_bytes(binary, name, size, address=None):
  elf = ELFFile(io.BytesIO(binary))
  if elf.elfclass != 32 or elf.little_endian or elf['e_machine'] != 'EM_MIPS':
    raise ValueError('Expected big-endian MIPS ELF32')
  symbols = elf.get_section_by_name('.symtab')
  matches = symbols.get_symbol_by_name(name)
  if not matches or len(matches) != 1:
    raise ValueError(f'Expected one definition of {name}')
  symbol = matches[0]
  if address is not None and symbol['st_value'] != address:
    raise ValueError(f'{name}: linked address differs from the original')
  section = elf.get_section(symbol['st_shndx'])
  start = symbol['st_value'] - section['sh_addr']
  end = start + size
  if symbol['st_size'] > size or end > section['sh_size']:
    raise ValueError(f'{name}: compiled function exceeds the original boundary')
  for other in symbols.iter_symbols():
    if (other['st_info']['type'] == 'STT_FUNC'
        and other['st_shndx'] == symbol['st_shndx']
        and start < other['st_value'] - section['sh_addr'] < end):
      raise ValueError(f'{name}: comparison would cross another function boundary')
  return section.data()[start:end]


def function_link_script(binary, entries, name, functions, bindings=None):
  """Resolve a function at its ROM address and preserve local jump destinations."""
  elf = ELFFile(io.BytesIO(binary))
  symbols = elf.get_section_by_name('.symtab')
  exported = {symbol.name for symbol in symbols.iter_symbols()
              if symbol['st_info']['type'] == 'STT_FUNC'
              and isinstance(symbol['st_shndx'], int)}
  if exported != set(entries):
    raise ValueError('Manifest does not describe every compiled function')
  symbol = symbols.get_symbol_by_name(name)[0]
  section = elf.get_section(symbol['st_shndx'])
  if section.name != '.text':
    raise ValueError(f'{name}: expected function in .text')
  start = symbol['st_value'] - section['sh_addr']
  end = start + symbol['st_size']
  for relocations in elf.iter_sections():
    if relocations['sh_type'] != 'SHT_REL' or relocations['sh_info'] != symbol['st_shndx']:
      continue
    relocation_symbols = elf.get_section(relocations['sh_link'])
    for relocation in relocations.iter_relocations():
      offset = relocation['r_offset']
      target = relocation_symbols.get_symbol(relocation['r_info_sym'])
      if (start <= offset < end and relocation['r_info_type'] == 4
          and target['st_info']['type'] == 'STT_SECTION'
          and target['st_shndx'] == symbol['st_shndx']):
        destination = (int.from_bytes(section.data()[offset:offset + 4], 'big')
                       & 0x3ffffff) << 2
        if not start <= destination < end:
          raise ValueError(f'{name}: section-relative jump crosses a function boundary; '
                           'recover the original compilation-unit layout')
  base = int(entries[name], 0) - start
  definitions = [f'{other} = {int(address, 0):#x};'
                 for other, address in entries.items() if other != name]
  definitions.extend(f'PROVIDE({item["symbol"]} = {item["address"]:#x});'
                     for item in functions if item['symbol'] not in entries)
  undefined = {symbol.name for symbol in symbols.iter_symbols()
               if symbol['st_shndx'] == 'SHN_UNDEF'}
  for canonical, address in (bindings or {}).items():
    address = int(address, 0)
    if not any(item.get('name') == canonical and item['address'] == address
               for item in functions):
      raise ValueError(f'{canonical}: binding differs from the inventory identity')
    if canonical in undefined:
      definitions.append(f'PROVIDE({canonical} = {address:#x});')
  definitions = '\n'.join(definitions)
  return definitions + f'\nSECTIONS {{ .text {base:#x} : SUBALIGN(4) {{ *(.text) }} }}\n'


def build_objects(build):
  objects = {}
  for command in json.loads((build / 'compile_commands.json').read_text()):
    source = Path(command['file']).resolve()
    arguments = shlex.split(command['command'])
    if source in objects:
      raise ValueError(f'Duplicate compiler outputs for {source}')
    objects[source] = Path(command['directory']) / arguments[arguments.index('-o') + 1]
  for source, object_path in json.loads((build / 'ido-objects.json').read_text()).items():
    source = Path(source).resolve()
    if source in objects:
      raise ValueError(f'Duplicate compiler outputs for {source}')
    objects[source] = Path(object_path)
  return objects


def classified_sources(manifest, drafts):
  if set(manifest) & set(drafts):
    raise ValueError('A source cannot be both exact and draft')
  exact_functions = {name for entries in manifest.values() for name in entries}
  exact_addresses = {int(address, 0) for entries in manifest.values() for address in entries.values()}
  for source, entry in drafts.items():
    if not source.startswith('src/drafts/') or not entry.get('function'):
      raise ValueError('Draft sources require a function identity under src/drafts')
    if entry['function'] in exact_functions or int(entry['address'], 0) in exact_addresses:
      raise ValueError('A draft cannot duplicate an exact function')
  return set(manifest) | set(drafts)


def main():
  reference = ROOT / '.wiswa-ci/reference'
  memory = (reference / 'ram.bin').read_bytes()
  if hashlib.sha256(memory).hexdigest() != RAM_SHA256:
    raise ValueError('Reference image hash differs from the original ROM')
  functions = json.loads((reference / 'functions.json').read_text())
  inventory = {item['address']: item for item in functions}
  manifest = json.loads((ROOT / 'tools/matching.json').read_text())
  drafts = json.loads((ROOT / 'tools/drafts.json').read_text())
  sources = classified_sources(manifest, drafts)
  bindings = json.loads((ROOT / 'tools/function-bindings.json').read_text())
  if not set(bindings['sources']) <= set(manifest):
    raise ValueError('Function bindings refer to an unlisted source')
  if sources != {str(path.relative_to(ROOT)) for path in (ROOT / 'src').rglob('*.c')}:
    raise ValueError('Every C source must be classified as exact or draft')
  subprocess.run(['cmake', '--preset', 'n64-us'], cwd=ROOT, check=True)
  subprocess.run(['cmake', '--build', '--preset', 'n64-us'], cwd=ROOT, check=True)
  build = ROOT / 'build/n64-us'
  objects = build_objects(build)
  if set(objects) != {(ROOT / source).resolve() for source in sources}:
    raise ValueError('Every source must have exactly one compiler output')
  linker = ROOT / '.wiswa-ci/toolchains/bin/mips-ld'
  output = ROOT / '.wiswa-ci/matching'
  output.mkdir(parents=True, exist_ok=True)
  matched = []
  for source, entries in manifest.items():
    stem = source.replace('/', '_')
    object_path = objects[(ROOT / source).resolve()]
    object_bytes = object_path.read_bytes()
    for name, text_address in entries.items():
      address = int(text_address, 0)
      function = inventory[address]
      if name not in (function['symbol'], function['name']):
        raise ValueError(f'{name}: inventory address differs')
      size = function['size']
      function_bytes(object_bytes, name, size)
      script = output / (stem + '_' + name + '.ld')
      targets = {**bindings['default'], **bindings['sources'].get(source, {})}
      script.write_text(function_link_script(object_bytes, entries, name, functions, targets))
      executable = script.with_suffix('.elf')
      subprocess.run([str(linker), '-T', str(script),
                      '-T', str(ROOT / 'tools/symbols.ld'),
                      str(object_path), '-o', str(executable)], cwd=ROOT, check=True)
      actual = function_bytes(executable.read_bytes(), name, size, address)
      expected = memory[address - BASE:address - BASE + size]
      compare(actual, expected, name)
      matched.append({'name': name, 'address': address, 'size': size, 'source': source})
      print(f'MATCH {address:08x} {size:5d} {name}')
  (output / 'report.json').write_text(json.dumps(matched, indent=2) + '\n')
  print(f'{len(matched)}/{len(functions)} inventoried ROM functions match '
        f'({sum(item["size"] for item in matched)} bytes)')
  print(f'{len(drafts)} draft sources excluded from exact-match totals')


if __name__ == '__main__':
  main()
