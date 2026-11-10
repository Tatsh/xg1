"""Read compiler-defined procedure extents from IDO ECOFF debugging records."""

import struct


def ecoff_functions(elf):
  section = elf.get_section_by_name('.mdebug')
  if section is None:
    raise ValueError('IDO compilation unit requires ECOFF procedure records')
  data = section.data()
  base = section['sh_offset']

  def records(offset, count, size):
    offset -= base
    if count < 0 or offset < 0 or count > len(data) // size or offset + count * size > len(data):
      raise ValueError('ECOFF table exceeds its debugging section')
    return [data[offset + index * size:offset + (index + 1) * size] for index in range(count)]

  if len(data) < 96 or elf.little_endian or elf.elfclass != 32:
    raise ValueError('Expected big-endian 32-bit ECOFF header')
  magic, version, *header = struct.unpack_from('>HH23I', data)
  if magic != 0x7009 or version != 0x0313:
    raise ValueError('Unsupported IDO ECOFF header')
  descriptors = records(header[18], header[17], 72)
  procedures = records(header[6], header[5], 52)
  symbols = records(header[8], header[7], 12)
  strings = b''.join(records(header[14], header[13], 1))
  functions = {}
  seen_procedures = set()
  seen_symbols = set()
  for descriptor in descriptors:
    _, _, string_base, string_size, symbol_base, symbol_count = struct.unpack_from('>6I', descriptor)
    procedure_base, procedure_count = struct.unpack_from('>HH', descriptor, 40)
    if (string_base + string_size > len(strings) or symbol_base + symbol_count > len(symbols)
        or procedure_base + procedure_count > len(procedures)):
      raise ValueError('ECOFF file descriptor exceeds its tables')
    local = [struct.unpack('>3I', item)
             for item in symbols[symbol_base:symbol_base + symbol_count]]
    starts = {index for index, (_, _, flags) in enumerate(local)
              if flags >> 26 in (6, 14) and (flags >> 21) & 31 == 1}
    for index in range(procedure_base, procedure_base + procedure_count):
      if index in seen_procedures:
        raise ValueError('Duplicate ECOFF procedure descriptor')
      seen_procedures.add(index)
      address, symbol_index = struct.unpack_from('>2I', procedures[index])
      if symbol_index not in starts or symbol_base + symbol_index in seen_symbols:
        raise ValueError('ECOFF procedure lacks a unique text symbol')
      seen_symbols.add(symbol_base + symbol_index)
      iss, value, _ = local[symbol_index]
      if value != address or iss >= string_size:
        raise ValueError('ECOFF procedure identity differs from its descriptor')
      start = string_base + iss
      end = strings.find(b'\0', start, string_base + string_size)
      if end < 0:
        raise ValueError('Unterminated ECOFF procedure name')
      name = strings[start:end].decode('ascii')
      ends = [size for end_index, (_, size, flags) in enumerate(local)
              if end_index > symbol_index and flags >> 26 == 8
              and (flags >> 21) & 31 == 1 and flags & 0xfffff == symbol_index]
      if len(ends) != 1 or not name or name in functions or ends[0] <= 0:
        raise ValueError('ECOFF procedure lacks a unique name and complete extent')
      functions[name] = (address, ends[0])
    if any(symbol_base + index not in seen_symbols for index in starts):
      raise ValueError('ECOFF text symbol lacks a procedure descriptor')
  if seen_procedures != set(range(len(procedures))) or not functions:
    raise ValueError('Incomplete ECOFF procedure table')
  return functions


def unit_extents(elf, entries=None):
  """Validate every IDO procedure and complete instruction coverage in its original object."""
  extents = ecoff_functions(elf)
  if entries is not None and set(extents) != set(entries):
    raise ValueError('Manifest must describe every compilation-unit procedure')
  section = elf.get_section_by_name('.text')
  if (elf['e_machine'] != 'EM_MIPS' or elf['e_type'] != 'ET_REL' or section is None
      or section['sh_addr'] != 0 or section['sh_addralign'] not in (4, 8, 16, 32)):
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
