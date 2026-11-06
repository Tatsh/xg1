"""Report assembly similarity for partial C drafts without accepting exact matches."""

import hashlib
import json
import subprocess

import diff
from elftools.elf.elffile import ELFFile

from ido_symbols import ecoff_functions
from match import build_objects, classified_sources, draft_functions
from reference import BASE, RAM_SHA256, ROOT


def configuration():
  return diff.Config(
      arch=diff.get_arch('mips'), diff_obj=False, file=None, ref_file=None,
      make=False, source_old_binutils=True, diff_section='.text', inlines=False,
      max_function_size_lines=1000000, max_function_size_bytes=4000000,
      formatter=diff.PlainFormatter(column_width=65), diff_mode=diff.DiffMode.NORMAL,
      base_shift=0, skip_lines=0, compress=None, show_rodata_refs=False,
      show_branches=True, show_line_numbers=False, show_source=False,
      stop_at_ret=None, ignore_large_imms=False, ignore_addr_diffs=False,
      algorithm='levenshtein', reg_categories={}, diff_function_symbols=False,
  )


def draft_body(elf, name, address):
  """Require one sized function followed only by ELF section-alignment padding."""
  bodies = [symbol for symbol in elf.get_section_by_name('.symtab').iter_symbols()
            if symbol['st_info']['type'] == 'STT_FUNC'
            and isinstance(symbol['st_shndx'], int)]
  if len(bodies) != 1 or bodies[0].name != name or bodies[0]['st_value'] != address:
    raise ValueError('Draft requires one complete function at text offset zero')
  body = bodies[0]
  section = elf.get_section(body['st_shndx'])
  size = body['st_size']
  alignment = section['sh_addralign']
  if (section.name != '.text' or section['sh_addr'] != address or size <= 0 or size % 4
      or alignment not in (4, 8, 16) or size > section['sh_size']):
    raise ValueError('Invalid draft function boundary')
  padding = section.data()[size:]
  if padding and (len(padding) != (-size) % alignment or any(padding)):
    raise ValueError('Draft has code outside its function boundary')
  return section.data()[:size]


def unit_extents(elf, entries):
  extents = ecoff_functions(elf)
  if set(extents) != set(entries):
    raise ValueError('Draft manifest must describe every compilation-unit procedure')
  section = elf.get_section_by_name('.text')
  if (elf['e_machine'] != 'EM_MIPS' or section is None or section['sh_addr'] != 0
      or section['sh_addralign'] not in (4, 8, 16)):
    raise ValueError('Invalid compilation-unit text section')
  position = 0
  for start, size in sorted(extents.values()):
    if start != position or size <= 0 or size % 4 or start + size > section['sh_size']:
      raise ValueError('Compilation-unit procedures must cover every instruction exactly once')
    position = start + size
  padding = section.data()[position:]
  if padding and (len(padding) != (-position) % section['sh_addralign'] or any(padding)):
    raise ValueError('Compilation unit has code outside its procedure boundaries')
  for symbol in elf.get_section_by_name('.symtab').iter_symbols():
    if symbol['st_info']['type'] == 'STT_FUNC' and isinstance(symbol['st_shndx'], int):
      if (symbol.name not in extents or symbol['st_value'] != extents[symbol.name][0]
          or symbol['st_size'] != extents[symbol.name][1]
          or elf.get_section(symbol['st_shndx']).name != '.text'):
        raise ValueError('ELF and ECOFF procedure boundaries differ')
  return extents


def main():
  scratch = ROOT / '.wiswa-ci'
  reference = scratch / 'reference/ram.bin'
  memory = reference.read_bytes()
  if hashlib.sha256(memory).hexdigest() != RAM_SHA256:
    raise ValueError('Reference image hash differs from the original ROM')
  drafts = json.loads((ROOT / 'tools/drafts.json').read_text())
  exact = json.loads((ROOT / 'tools/matching.json').read_text())
  classified_sources(exact, drafts)
  functions = json.loads((scratch / 'reference/functions.json').read_text())
  inventory = {item['address']: item for item in functions}
  subprocess.run(['cmake', '--preset', 'n64-us'], cwd=ROOT, check=True)
  subprocess.run(['cmake', '--build', '--preset', 'n64-us'], cwd=ROOT, check=True)
  objects = build_objects(ROOT / 'build/n64-us')
  output = scratch / 'drafts'
  output.mkdir(parents=True, exist_ok=True)
  objdump = str(scratch / 'toolchains/binutils-2.9.5/objdump')
  linker = str(scratch / 'toolchains/bin/mips-ld')
  config = configuration()
  records = []
  for source, entry in drafts.items():
    entries = draft_functions(entry)
    for name, text_address in entries.items():
      function = inventory[int(text_address, 0)]
      if name not in (function['symbol'], function['name']):
        raise ValueError('Draft identity differs from the original inventory')
    address = int(entry['text_address'] if 'functions' in entry else entry['address'], 0)
    object_path = objects[(ROOT / source).resolve()]
    with object_path.open('rb') as stream:
      elf = ELFFile(stream)
      extents = (unit_extents(elf, entries) if 'functions' in entry else
                 {entry['function']: (0, len(draft_body(elf, entry['function'], 0)))})
      first = min(extents, key=lambda name: extents[name][0])
      if address != int(entries[first], 0):
        raise ValueError('Draft text base differs from its first original procedure')
      text_size = elf.get_section_by_name('.text')['sh_size']
      definitions = [f'PROVIDE({item["symbol"]} = {item["address"]:#x});'
                     for item in functions if item['symbol'] not in entries]
      exported = {symbol.name: symbol['st_value']
                  for symbol in elf.get_section_by_name('.symtab').iter_symbols()
                  if symbol['st_info']['type'] == 'STT_FUNC'
                  and isinstance(symbol['st_shndx'], int)}
    stem = output / (next(iter(entries)) if 'functions' not in entry else object_path.stem)
    script = stem.with_suffix('.ld')
    script.write_text(
        f'SECTIONS {{ .text {address:#x} : SUBALIGN(4) {{ *(.text) }}\n'
        f' .rdata {int(entry["rodata_address"], 0):#x} : SUBALIGN(4) '
        '{ *(.rdata) *(.rodata) } }\n' + '\n'.join(definitions) + '\n')
    executable = stem.with_suffix('.elf')
    subprocess.run([linker, '-m', 'elf32ebmip', '-T', str(script),
                    '-T', str(ROOT / 'tools/symbols.ld'),
                    '-T', str(ROOT / 'tools/draft-symbols.ld'), '-e', hex(address),
                    str(object_path), '-o', str(executable)], check=True, cwd=ROOT)
    with executable.open('rb') as stream:
      elf = ELFFile(stream)
      if any(item.name and item['st_shndx'] == 'SHN_UNDEF'
             for item in elf.get_section_by_name('.symtab').iter_symbols()):
        raise ValueError('Draft has unresolved references')
      if elf.get_section_by_name('.text')['sh_addr'] != address:
        raise ValueError('Draft entry differs from the original address')
      section = elf.get_section_by_name('.text')
      end = max(start + size for start, size in extents.values())
      if section['sh_size'] != text_size or any(section.data()[end:]):
        raise ValueError('Linked draft differs from its validated function extent')
      for name, offset in exported.items():
        symbols = elf.get_section_by_name('.symtab').get_symbol_by_name(name)
        if not symbols or len(symbols) != 1 or symbols[0]['st_value'] != address + offset:
          raise ValueError('Linked draft symbol differs from its validated procedure')
      text = section.data()
    for name, text_address in entries.items():
      original_address = int(text_address, 0)
      function = inventory[original_address]
      offset, size = extents[name]
      compiled_address = address + offset
      code = text[offset:offset + size]
      original = memory[original_address - BASE:original_address - BASE + function['size']]
      base_dump = subprocess.check_output([
          objdump, '-D', '--disassemble-zeroes', '-b', 'binary', '-m', 'mips:4000', '-EB',
          f'--adjust-vma={BASE:#x}', f'--start-address={original_address:#x}',
          f'--stop-address={original_address + len(original):#x}', str(reference),
      ], text=True, stderr=subprocess.DEVNULL)
      current_dump = subprocess.check_output(
          [objdump, '-d', '--disassemble-zeroes', f'--start-address={compiled_address:#x}',
           f'--stop-address={compiled_address + len(code):#x}', str(executable)], text=True)
      base_lines = diff.process(base_dump, config)
      current_lines = diff.process(current_dump, config)
      if len(base_lines) * 4 != len(original) or len(current_lines) * 4 != len(code):
        raise ValueError('Disassembly omits function instructions')
      control = diff.do_diff(base_lines, base_lines, config)
      result = diff.do_diff(base_lines, current_lines, config)
      if control.score != 0 or result.max_score != len(base_lines) * 100:
        raise ValueError('Unexpected asm-differ score scale')
      percent = 100 * (1 - result.score / result.max_score)
      record = {
          'source': source, 'function': name, 'address': original_address,
          'compiled_address': compiled_address,
          'original_bytes': len(original), 'compiled_bytes': len(code),
          'assembly_similarity_percent': percent, 'difference': result.score,
          'maximum_difference': result.max_score, 'exact_bytes': code == original,
          'sha256': hashlib.sha256(code).hexdigest(),
      }
      records.append(record)
      (output / name).with_suffix('.txt').write_text(
          config.formatter.table(diff.align_diffs(result, result, config)) + '\n')
      print(f'DRAFT {original_address:08x} {percent:.2f}% assembly similarity {name}; '
            f'exact bytes: {record["exact_bytes"]}')
  (output / 'report.json').write_text(json.dumps(records, indent=2) + '\n')
  lines = [
      '# Partial C drafts', '',
      'Drafts use [asm-differ](https://github.com/simonlindholm/asm-differ) at commit',
      '`0dd09af8f8008f1f880327cf0aca3b26d2562ea2`,',
      'with its default Levenshtein alignment and penalty weights. Similarity is',
      '`100 * (1 - difference / maximum_difference)`. Stack, register, reordering,',
      'insertion, and deletion differences retain their standard penalties.', '',
      'Assembly similarity is separate from exact ROM-byte equality. Drafts do not',
      'contribute to [exact-match progress](PROGRESS.md). Read-only compilation-unit',
      'layout, unresolved fields, and numeric state identifiers remain unfinished.', '',
      'Compilation-unit drafts preserve their compiled layout and internal calls. Function',
      'boundaries follow compiler ELF or ECOFF records, including unreachable instructions.',
      'Only proven trailing section-alignment bytes are excluded. Compiled addresses can',
      'differ from ROM addresses while a draft layout remains unfinished.', '',
      '| Function | Address | Assembly similarity | Original bytes | Compiled bytes | Exact bytes |',
      '| --- | --- | --- | --- | --- | --- |',
  ]
  for item in records:
    lines.append(f'| [{item["function"]}]({item["source"]}) | '
                 f'`0x{item["address"]:08x}` | '
                 f'{item["assembly_similarity_percent"]:.2f}% | '
                 f'{item["original_bytes"]} | {item["compiled_bytes"]} | '
                 f'{"Yes" if item["exact_bytes"] else "No"} |')
  lines += ['', 'Regenerate with `.sbclaude-venv/bin/python tools/draft-score.py`.',
            'Detailed scores, linked objects, and assembly diffs are under `.wiswa-ci/drafts/`.', '']
  (ROOT / 'DRAFTS.md').write_text('\n'.join(lines))


if __name__ == '__main__':
  main()
