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


def function_bytes(binary, name, size):
  elf = ELFFile(io.BytesIO(binary))
  if elf.elfclass != 32 or elf.little_endian or elf['e_machine'] != 'EM_MIPS':
    raise ValueError('Expected big-endian MIPS ELF32')
  symbols = elf.get_section_by_name('.symtab')
  matches = symbols.get_symbol_by_name(name)
  if not matches or len(matches) != 1:
    raise ValueError(f'Expected one definition of {name}')
  symbol = matches[0]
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


def main():
  reference = ROOT / '.wiswa-ci/reference'
  memory = (reference / 'ram.bin').read_bytes()
  if hashlib.sha256(memory).hexdigest() != RAM_SHA256:
    raise ValueError('Reference image hash differs from the original ROM')
  functions = json.loads((reference / 'functions.json').read_text())
  inventory = {item['address']: item for item in functions}
  manifest = json.loads((ROOT / 'tools/matching.json').read_text())
  if set(manifest) != {str(path.relative_to(ROOT)) for path in (ROOT / 'src').rglob('*.c')}:
    raise ValueError('Every C source must be listed in tools/matching.json')
  subprocess.run(['cmake', '--preset', 'n64-us'], cwd=ROOT, check=True)
  subprocess.run(['cmake', '--build', '--preset', 'n64-us'], cwd=ROOT, check=True)
  build = ROOT / 'build/n64-us'
  objects = build_objects(build)
  if set(objects) != {(ROOT / source).resolve() for source in manifest}:
    raise ValueError('Every source must have exactly one compiler output')
  linker = ROOT / '.wiswa-ci/toolchains/bin/mips-ld'
  output = ROOT / '.wiswa-ci/matching'
  output.mkdir(parents=True, exist_ok=True)
  matched = []
  for source, entries in manifest.items():
    stem = source.replace('/', '_')
    object_path = objects[(ROOT / source).resolve()]
    first_address = int(next(iter(entries.values())), 0)
    script = output / (stem + '.ld')
    definitions = '\n'.join(f'PROVIDE({item["symbol"]} = {item["address"]:#x});'
                            for item in functions if item['symbol'] not in entries)
    script.write_text(definitions + '\nSECTIONS { .text ' + hex(first_address)
                      + ' : SUBALIGN(4) { *(.text) } }\n')
    executable = output / (stem + '.elf')
    subprocess.run([str(linker), '-T', str(script),
                    '-T', str(ROOT / 'tools/symbols.ld'),
                    str(object_path), '-o', str(executable)], cwd=ROOT, check=True)
    binary = executable.read_bytes()
    compiled = ELFFile(io.BytesIO(binary)).get_section_by_name('.symtab')
    exported = {symbol.name for symbol in compiled.iter_symbols()
                if symbol['st_info']['type'] == 'STT_FUNC'
                and symbol['st_shndx'] != 'SHN_ABS'}
    if exported != set(entries):
      raise ValueError(f'{source}: manifest does not describe every compiled function')
    for name, text_address in entries.items():
      address = int(text_address, 0)
      function = inventory[address]
      if function['symbol'] != name:
        raise ValueError(f'{name}: inventory address differs')
      size = function['size']
      actual = function_bytes(binary, name, size)
      expected = memory[address - BASE:address - BASE + size]
      compare(actual, expected, name)
      matched.append({'name': name, 'address': address, 'size': size, 'source': source})
      print(f'MATCH {address:08x} {size:5d} {name}')
  (output / 'report.json').write_text(json.dumps(matched, indent=2) + '\n')
  print(f'{len(matched)}/{len(functions)} inventoried ROM functions match '
        f'({sum(item["size"] for item in matched)} bytes)')


if __name__ == '__main__':
  main()
