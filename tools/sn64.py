"""Compile C units with SN GCC and ASN64."""

import io
import os
from pathlib import Path
import re
import struct
import subprocess
import sys

from elftools.elf.elffile import ELFFile

ROOT = Path(__file__).resolve().parents[1]
ASSEMBLERS = {
    '2.56': ROOT / '.wiswa-ci/toolchains/sn64-0001-probe/asn64.exe',
    '2.72': ROOT / '.wiswa-ci/toolchains/sn64-0006-probe/asn64.exe',
}


def function_metadata(binary, assembly):
  """Restore the sole function's ELF size from its assembler boundaries."""
  entries = re.findall(r'^\s*\.ent\s+(\w+)\s*$', assembly, re.MULTILINE)
  ends = re.findall(r'^\s*\.end\s+(\w+)\s*$', assembly, re.MULTILINE)
  if len(entries) != 1 or ends != entries:
    raise ValueError('SN64 units require exactly one complete assembler function')
  elf = ELFFile(io.BytesIO(binary))
  if (elf.elfclass != 32 or elf.little_endian or elf['e_machine'] != 'EM_MIPS'
      or elf['e_type'] != 'ET_REL'):
    raise ValueError('Expected big-endian MIPS ELF32')
  text = elf.get_section_by_name('.text')
  symbols = elf.get_section_by_name('.symtab')
  candidates = [(index, symbol) for index, symbol in enumerate(symbols.iter_symbols())
                if symbol.name == entries[0]]
  if len(candidates) != 1 or not text['sh_size'] or text['sh_size'] % 4:
    raise ValueError('Expected one function definition and complete instruction words')
  index, symbol = candidates[0]
  if (elf.get_section(symbol['st_shndx']).name != '.text' or symbol['st_value'] != 0
      or symbol['st_size'] != 0 or symbol['st_info']['type'] != 'STT_FUNC'
      or len([item for item in symbols.iter_symbols()
              if item['st_info']['type'] == 'STT_FUNC']) != 1):
    raise ValueError('Expected a sole unsized function at the start of .text')
  result = bytearray(binary)
  offset = symbols['sh_offset'] + index * symbols['sh_entsize']
  struct.pack_into('>I', result, offset + 8, text['sh_size'])
  updated = ELFFile(io.BytesIO(result))
  for section in elf.iter_sections():
    if section.name != '.symtab' and section['sh_type'] != 'SHT_NOBITS':
      if section.data() != updated.get_section_by_name(section.name).data():
        raise ValueError('Function metadata update changed section bytes')
  return bytes(result)


def frontend_command(arguments):
  """Select a pinned compiler release without forwarding launcher options to GCC."""
  command = list(arguments)
  release = '0001'
  if command[:1] == ['--frontend-release']:
    if len(command) < 3 or command[1] not in ('0001', '0006'):
      raise ValueError('Expected pinned SN64 frontend release 0001 or 0006 and a compiler command')
    release, command = command[1], command[2:]
  return ROOT / f'.wiswa-ci/toolchains/sn64-{release}-probe', command


def text_alignments(assembly):
  """Return .align operands that apply to .text; data and jump table alignment is excluded."""
  section = 'text'
  values = []
  for line in assembly.splitlines():
    switch = re.match(r'^\s*\.(text|data|rdata|sdata|sbss|bss|lit4|lit8)\s*$', line)
    named = re.match(r'^\s*\.section\s+\.?([\w.]+)', line)
    alignment = re.match(r'^\s*\.align\s+(\S+)\s*$', line)
    if switch:
      section = switch.group(1)
    elif named:
      section = named.group(1)
    elif alignment and section == 'text':
      values.append(alignment.group(1))
  return values


def unit_function_metadata(binary, assembly, names):
  """Size an explicitly listed unit as a complete, ordered partition of its text."""
  if (len(names) < 2 or len(set(names)) != len(names)
      or any(not re.fullmatch(r'[A-Za-z_]\w*', name) for name in names)):
    raise ValueError('Expected distinct named unit procedures')
  markers = re.findall(r'^\s*\.(ent|end)\s+(\w+)\s*$', assembly, re.MULTILINE)
  if markers != [(kind, name) for name in names for kind in ('ent', 'end')]:
    raise ValueError('Unit assembler boundaries differ from declared procedures')
  if any(value != '2' for value in text_alignments(assembly)):
    raise ValueError('Unit procedures require four-byte assembler alignment')
  elf = ELFFile(io.BytesIO(binary))
  if (elf.elfclass != 32 or elf.little_endian or elf['e_machine'] != 'EM_MIPS'
      or elf['e_type'] != 'ET_REL'):
    raise ValueError('Expected big-endian MIPS ELF32')
  text = elf.get_section_by_name('.text')
  symbols = elf.get_section_by_name('.symtab')
  procedures = [(index, symbol) for index, symbol in enumerate(symbols.iter_symbols())
                if symbol['st_info']['type'] == 'STT_FUNC']
  procedures.sort(key=lambda item: item[1]['st_value'])
  if (not text['sh_size'] or text['sh_size'] % 4
      or [symbol.name for _, symbol in procedures] != names
      or procedures[0][1]['st_value'] != 0):
    raise ValueError('Unit ELF procedures differ from complete declared text')
  result = bytearray(binary)
  for position, (index, symbol) in enumerate(procedures):
    start = symbol['st_value']
    end = (procedures[position + 1][1]['st_value'] if position + 1 < len(procedures)
           else text['sh_size'])
    if (symbol['st_size'] != 0 or not isinstance(symbol['st_shndx'], int)
        or elf.get_section(symbol['st_shndx']).name != '.text'
        or start % 4 or end % 4 or end <= start or end > text['sh_size']):
      raise ValueError('Unit requires unsized, contiguous text procedures')
    offset = symbols['sh_offset'] + index * symbols['sh_entsize']
    struct.pack_into('>I', result, offset + 8, end - start)
  updated = ELFFile(io.BytesIO(result))
  for section in elf.iter_sections():
    if section.name != '.symtab' and section['sh_type'] != 'SHT_NOBITS':
      if section.data() != updated.get_section_by_name(section.name).data():
        raise ValueError('Unit metadata update changed section bytes')
  return bytes(result)


def assembler_command(arguments):
  """Select a pinned ASN64 release; 2.56 aligns a double literal after a float on four bytes."""
  command = list(arguments)
  release = '2.72'
  if command[:1] == ['--assembler-release']:
    if len(command) < 3 or command[1] not in ASSEMBLERS:
      raise ValueError('Expected pinned ASN64 release 2.56 or 2.72 and a compiler command')
    release, command = command[1], command[2:]
  return ASSEMBLERS[release], command


def main():
  assembler, arguments = assembler_command(sys.argv[1:])
  sn64, command = frontend_command(arguments)
  names = None
  if command[:1] == ['--unit-functions']:
    if len(command) < 3:
      raise ValueError('Expected named unit procedures and a compiler command')
    names, command = command[1].split(','), command[2:]
  if command.count('-o') != 1 or command.count('-c') != 1:
    raise ValueError('Expected one CMake C compilation command')
  output_index = command.index('-o') + 1
  output = Path(command[output_index]).resolve()
  stem = output.relative_to(ROOT)
  intermediate = stem.with_suffix('.i')
  assembly = stem.with_suffix('.s')
  link_object = stem.with_suffix('.lnk')
  temporary = ROOT / '.wiswa-ci/tmp'
  temporary.mkdir(parents=True, exist_ok=True)
  environment = {**os.environ, 'TMPDIR': str(temporary)}
  preprocess = command.copy()
  preprocess[preprocess.index('-c')] = '-E'
  preprocess[output_index] = str(ROOT / intermediate)
  # SN64 uses unsigned int for sizeof; GCC's generic header fallback uses unsigned long.
  subprocess.run([*preprocess, '-D__SIZE_TYPE__=unsigned int', '-P'], check=True, env=environment)
  wibo = ROOT / '.wiswa-ci/toolchains/host/wibo-1.2.0'
  options = [item for item in command[1:]
             if item.startswith(('-m', '-f', '-O', '-G', '-W')) and not item.startswith('-Wa,')]
  subprocess.run([str(wibo), str(sn64 / 'cc1n64.exe'), '-quiet', *options, str(intermediate),
                  '-o', str(assembly)], cwd=ROOT, check=True, env=environment)
  if '-mmips-as' in options:
    # ASN64 rejects the MIPS assembler's branch optimisation directive.
    path = ROOT / assembly
    path.write_bytes(path.read_bytes().replace(b'\t.set\tnobopt\r\n', b''))
  subprocess.run([str(wibo), str(assembler), '-mips3', '-mfp64', '-G0',
                  '-o', str(link_object), str(assembly)], cwd=ROOT, check=True, env=environment)
  converter = ROOT / '.wiswa-ci/toolchains/psyq-parser-probe/psyq-obj-parser'
  subprocess.run([str(converter), str(link_object), '-o', str(stem), '-b', '-n'],
                 cwd=ROOT, check=True, env=environment)
  binary, source = output.read_bytes(), (ROOT / assembly).read_text()
  output.write_bytes(unit_function_metadata(binary, source, names)
                     if names is not None else function_metadata(binary, source))
  subprocess.run([sys.executable, str(ROOT / '.wiswa-ci/section-alignment.py'), str(output), '.rdata=4'],
                 check=True)


if __name__ == '__main__':
  main()
