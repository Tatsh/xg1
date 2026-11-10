"""Compile reconstructed C and assembly against the original function and data bytes."""

import hashlib
import io
import json
from pathlib import Path
import re
import shlex
import subprocess

from elftools.elf.elffile import ELFFile

from ido_symbols import unit_extents
from reference import BASE, RAM_SHA256, ROOT


def is_draft_source(source):
  return source.startswith(('src/common/drafts/', 'src/n64/drafts/',
                            'src/common/libultra/drafts/', 'src/n64/libultra/drafts/'))


def ido_procedures(elf, entries=None):
  """Read recognised IDO records without treating GNU ECOFF debug formats as IDO."""
  debug = elf.get_section_by_name('.mdebug')
  if (elf['e_type'] == 'ET_REL' and debug is not None
      and debug.data()[:4] == bytes.fromhex('70090313')):
    return unit_extents(elf, entries)
  return None


def compare(actual, expected, name):
  if actual != expected:
    difference = next((index for index, pair in enumerate(zip(actual, expected))
                       if pair[0] != pair[1]), min(len(actual), len(expected)))
    raise ValueError(f'{name}: byte mismatch at +{difference:#x}; '
                     f'compiled {actual.hex()}, expected {expected.hex()}')


def function_bytes(binary, name, size, address=None, original_object=None):
  elf = ELFFile(io.BytesIO(binary))
  if elf.elfclass != 32 or elf.little_endian or elf['e_machine'] != 'EM_MIPS':
    raise ValueError('Expected big-endian MIPS ELF32')
  source = ELFFile(io.BytesIO(original_object)) if original_object is not None else elf
  extents = ido_procedures(source)
  source_exports = {s.name for s in source.get_section_by_name('.symtab').iter_symbols()
                    if s['st_info']['type'] == 'STT_FUNC'
                    and isinstance(s['st_shndx'], int)}
  if extents is not None and set(extents) != source_exports:
    if name not in extents or extents[name][1] != size:
      raise ValueError(f'{name}: IDO procedure extent differs from the original boundary')
    section = elf.get_section_by_name('.text')
    if section is None or section['sh_size'] != source.get_section_by_name('.text')['sh_size']:
      raise ValueError('Linked IDO text differs from the complete compilation unit')
    start, _ = extents[name]
    if original_object is not None:
      if address is None or section['sh_addr'] + start != address:
        raise ValueError(f'{name}: linked address differs from the original')
      for procedure, (offset, _) in extents.items():
        matches = elf.get_section_by_name('.symtab').get_symbol_by_name(procedure)
        if (not matches or len(matches) != 1
            or matches[0]['st_value'] != section['sh_addr'] + offset
            or matches[0]['st_shndx'] == 'SHN_UNDEF'):
          raise ValueError(f'{procedure}: linked symbol differs from its IDO procedure')
    elif address is not None and section['sh_addr'] + start != address:
      raise ValueError(f'{name}: linked address differs from the original')
    return section.data()[start:start + size]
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


def readonly_sections(binary, bindings):
  """Validate complete read-only sections at explicit reference extents."""
  elf = ELFFile(io.BytesIO(binary))
  result = []
  for name, entry in bindings.items():
    section = elf.get_section_by_name(name)
    address, size = int(entry['address'], 0), entry['size']
    if (not re.fullmatch(r'\.[A-Za-z0-9_.]+', name) or section is None
        or section['sh_type'] != 'SHT_PROGBITS' or section['sh_flags'] & 7 != 2
        or not isinstance(size, int) or size <= 0 or section['sh_size'] != size
        or address < BASE or address + size > 0x100000000
        or address % max(1, section['sh_addralign'])):
      raise ValueError(f'{name}: invalid read-only section binding')
    result.append((name, address, size, section))
  return result


def verify_readonly_sections(binary, bindings, memory):
  """Compare every bound section byte after linking, including relocated jump entries."""
  for name, address, size, section in readonly_sections(binary, bindings):
    if section['sh_addr'] != address or address + size > BASE + len(memory):
      raise ValueError(f'{name}: linked section differs from the reference extent')
    compare(section.data(), memory[address - BASE:address - BASE + size], name)


def function_link_script(binary, entries, name, functions, bindings=None, sections=None):
  """Resolve a function at its ROM address and preserve local jump destinations."""
  elf = ELFFile(io.BytesIO(binary))
  symbols = elf.get_section_by_name('.symtab')
  exported = {symbol.name for symbol in symbols.iter_symbols()
              if symbol['st_info']['type'] == 'STT_FUNC'
              and isinstance(symbol['st_shndx'], int)}
  extents = ido_procedures(elf, entries)
  ido = extents is not None and set(extents) != exported
  if not ido and exported != set(entries):
    raise ValueError('Manifest does not describe every compiled function')
  symbol = None if ido else symbols.get_symbol_by_name(name)[0]
  section = elf.get_section_by_name('.text') if ido else elf.get_section(symbol['st_shndx'])
  if section.name != '.text':
    raise ValueError(f'{name}: expected function in .text')
  start, extent = extents[name] if ido else (symbol['st_value'] - section['sh_addr'],
                                            symbol['st_size'])
  end = start + extent
  base = int(entries[name], 0) - start
  if ido and any(int(entries[procedure], 0) != base + offset
                 for procedure, (offset, _) in extents.items()):
    raise ValueError('IDO procedure addresses differ from the original compilation-unit layout')
  text_index = elf.get_section_index('.text') if ido else symbol['st_shndx']
  for relocations in elf.iter_sections():
    if relocations['sh_type'] != 'SHT_REL' or relocations['sh_info'] != text_index:
      continue
    relocation_symbols = elf.get_section(relocations['sh_link'])
    for relocation in relocations.iter_relocations():
      offset = relocation['r_offset']
      target = relocation_symbols.get_symbol(relocation['r_info_sym'])
      if (start <= offset < end and relocation['r_info_type'] == 4
          and target['st_info']['type'] == 'STT_SECTION'
          and target['st_shndx'] == text_index):
        instruction = int.from_bytes(section.data()[offset:offset + 4], 'big')
        destination = (instruction & 0x3ffffff) << 2
        private_call = (ido and instruction >> 26 == 3
                        and destination in {offset for offset, _ in extents.values()})
        if not start <= destination < end and not private_call:
          raise ValueError(f'{name}: section-relative jump crosses a function boundary; '
                           'recover the original compilation-unit layout')
  definitions = [f'{other} = {int(address, 0):#x};'
                 for other, address in entries.items()
                 if other != name or ido and other not in exported]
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
  placements = ''.join(f' {section} {address:#x} : SUBALIGN(4) {{ *({section}) }}\n'
                       for section, address, _, _ in readonly_sections(binary, sections or {}))
  return (definitions + f'\nSECTIONS {{ .text {base:#x} : SUBALIGN(4) {{ *(.text) }}\n'
          + placements + '}\n')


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


def data_bytes(binary, name, size, address=None):
  """Read one complete, sized data object without section padding."""
  elf = ELFFile(io.BytesIO(binary))
  if elf.elfclass != 32 or elf.little_endian or elf['e_machine'] != 'EM_MIPS':
    raise ValueError('Expected big-endian MIPS ELF32')
  matches = elf.get_section_by_name('.symtab').get_symbol_by_name(name)
  if (not matches or len(matches) != 1
      or matches[0]['st_info']['type'] != 'STT_OBJECT'
      or not isinstance(matches[0]['st_shndx'], int)):
    raise ValueError(f'Expected one defined data object for {name}')
  symbol = matches[0]
  if size <= 0 or symbol['st_size'] != size:
    raise ValueError(f'{name}: compiled object size differs from the original')
  if address is not None and symbol['st_value'] != address:
    raise ValueError(f'{name}: linked address differs from the original')
  section = elf.get_section(symbol['st_shndx'])
  start = symbol['st_value'] - section['sh_addr']
  if (section['sh_type'] != 'SHT_PROGBITS' or section['sh_flags'] & 4
      or start < 0 or start + size > section['sh_size']):
    raise ValueError(f'{name}: expected complete initialised data')
  return section.data()[start:start + size]


def data_link_script(binary, entries):
  """Place data sections at verified addresses without changing internal layout."""
  elf = ELFFile(io.BytesIO(binary))
  symbols = elf.get_section_by_name('.symtab')
  defined_data = {symbol.name for symbol in symbols.iter_symbols()
                  if symbol['st_info']['type'] == 'STT_OBJECT'
                  and isinstance(symbol['st_shndx'], int)
                  and (symbol['st_size'] > 0 or symbol['st_info']['bind'] == 'STB_GLOBAL')}
  if not entries or defined_data != set(entries):
    raise ValueError('Manifest does not describe every compiled data object')
  if any(symbol['st_info']['type'] == 'STT_FUNC'
         and isinstance(symbol['st_shndx'], int) for symbol in symbols.iter_symbols()):
    raise ValueError('Data-only sources cannot define functions')
  sections = {}
  for name, entry in entries.items():
    data_bytes(binary, name, entry['size'])
    symbol = symbols.get_symbol_by_name(name)[0]
    section = elf.get_section(symbol['st_shndx'])
    base = int(entry['address'], 0) - symbol['st_value']
    if section.name in sections and sections[section.name] != base:
      raise ValueError('Data addresses differ from the compiled section layout')
    sections[section.name] = base
  body = '\n'.join(f' {name} {base:#x} : SUBALIGN(8) {{ *({name}) }}'
                   for name, base in sections.items())
  return f'SECTIONS {{\n{body}\n}}\n'


def reference_data(memory, name, address, size, functions):
  """Read data within the reference image and outside inventoried instructions."""
  if size <= 0 or address < BASE or address + size > BASE + len(memory):
    raise ValueError(f'{name}: data boundary exceeds the reference image')
  if any(address < function['address'] + function['size']
         and address + size > function['address'] for function in functions):
    raise ValueError(f'{name}: data overlaps an inventoried function')
  return memory[address - BASE:address - BASE + size]


def draft_functions(entry):
  if 'functions' in entry:
    if ('function' in entry or 'address' in entry or not isinstance(entry['functions'], dict)
        or not entry['functions']):
      raise ValueError('Compilation-unit drafts require an unambiguous function map')
    return entry['functions']
  if not entry.get('function') or not entry.get('address'):
    raise ValueError('Draft sources require a function identity and address')
  return {entry['function']: entry['address']}


def classified_sources(manifest, drafts, data=None):
  data = data or {}
  if set(manifest) & set(drafts):
    raise ValueError('A source cannot be both exact and draft')
  if set(data) & (set(manifest) | set(drafts)):
    raise ValueError('Data sources require a separate classification')
  exact_functions = {name for entries in manifest.values() for name in entries}
  exact_addresses = {int(address, 0) for entries in manifest.values() for address in entries.values()}
  data_names = set()
  data_ranges = []
  for entries in data.values():
    if not entries:
      raise ValueError('Data sources require object identities and sizes')
    for name, entry in entries.items():
      address = int(entry['address'], 0)
      size = entry['size']
      if type(size) is not int or size <= 0:
        raise ValueError('Data objects require a positive size')
      if name in exact_functions or name in data_names or address in exact_addresses:
        raise ValueError('Data cannot duplicate another exact symbol')
      if any(address < end and address + size > start for start, end in data_ranges):
        raise ValueError('Data object ranges cannot overlap')
      data_names.add(name)
      data_ranges.append((address, address + size))
  draft_names = set()
  draft_addresses = set()
  for source, entry in drafts.items():
    if not is_draft_source(source):
      raise ValueError('Draft sources require a platform or shared draft directory')
    for name, text_address in draft_functions(entry).items():
      address = int(text_address, 0)
      if not name:
        raise ValueError('Draft sources require a function identity')
      if (name in exact_functions or address in exact_addresses or name in data_names
          or any(start <= address < end for start, end in data_ranges)):
        raise ValueError('A draft cannot duplicate an exact function or data object')
      if name in draft_names or address in draft_addresses:
        raise ValueError('A draft cannot duplicate another draft function')
      draft_names.add(name)
      draft_addresses.add(address)
  return set(manifest) | set(drafts) | set(data)


def main():
  reference = ROOT / '.wiswa-ci/reference'
  memory = (reference / 'ram.bin').read_bytes()
  if hashlib.sha256(memory).hexdigest() != RAM_SHA256:
    raise ValueError('Reference image hash differs from the original ROM')
  functions = json.loads((reference / 'functions.json').read_text())
  inventory = {item['address']: item for item in functions}
  manifest = json.loads((ROOT / 'tools/matching.json').read_text())
  drafts = json.loads((ROOT / 'tools/drafts.json').read_text())
  data = json.loads((ROOT / 'tools/matching-data.json').read_text())
  sources = classified_sources(manifest, drafts, data)
  bindings = json.loads((ROOT / 'tools/function-bindings.json').read_text())
  sections = json.loads((ROOT / 'tools/section-bindings.json').read_text())
  if not set(sections) <= set(manifest):
    raise ValueError('Section bindings refer to an unlisted source')
  if not set(bindings['sources']) <= set(manifest):
    raise ValueError('Function bindings refer to an unlisted source')
  source_files = (path for path in (ROOT / 'src').rglob('*')
                  if path.suffix in ('.c', '.s'))
  if sources != {str(path.relative_to(ROOT)) for path in source_files}:
    raise ValueError('Every C or assembly source must be classified as exact, data, or draft')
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
      section_bindings = sections.get(source, {})
      script.write_text(function_link_script(
          object_bytes, entries, name, functions, targets, section_bindings))
      executable = script.with_suffix('.elf')
      subprocess.run([str(linker), '-T', str(script),
                      '-T', str(ROOT / 'tools/symbols.ld'),
                      str(object_path), '-o', str(executable)], cwd=ROOT, check=True)
      linked = executable.read_bytes()
      verify_readonly_sections(linked, section_bindings, memory)
      actual = function_bytes(linked, name, size, address, original_object=object_bytes)
      expected = memory[address - BASE:address - BASE + size]
      compare(actual, expected, name)
      matched.append({'name': name, 'address': address, 'size': size, 'source': source})
      print(f'MATCH {address:08x} {size:5d} {name}')
  matched_data = []
  for source, entries in data.items():
    object_path = objects[(ROOT / source).resolve()]
    script = output / (source.replace('/', '_') + '_data.ld')
    script.write_text(data_link_script(object_path.read_bytes(), entries))
    executable = script.with_suffix('.elf')
    subprocess.run([str(linker), '-T', str(script), '-T', str(ROOT / 'tools/symbols.ld'),
                    '-e', '0', str(object_path), '-o', str(executable)], cwd=ROOT, check=True)
    binary = executable.read_bytes()
    for name, entry in entries.items():
      address = int(entry['address'], 0)
      size = entry['size']
      compare(data_bytes(binary, name, size, address),
              reference_data(memory, name, address, size, functions), name)
      matched_data.append({'name': name, 'address': address, 'size': size, 'source': source})
      print(f'DATA MATCH {address:08x} {size:5d} {name}')
  (output / 'report.json').write_text(json.dumps(matched, indent=2) + '\n')
  (output / 'data-report.json').write_text(json.dumps(matched_data, indent=2) + '\n')
  print(f'{len(matched)}/{len(functions)} inventoried ROM functions match '
        f'({sum(item["size"] for item in matched)} bytes)')
  print(f'{len(drafts)} draft sources excluded from exact-match totals')
  print(f'{len(matched_data)} data objects match '
        f'({sum(item["size"] for item in matched_data)} bytes), separate from routine totals')


if __name__ == '__main__':
  main()
