"""Capture XG1 code bytes and function boundaries without modifying Ghidra."""

import argparse
from collections import Counter
from concurrent.futures import ThreadPoolExecutor
import hashlib
import json
from pathlib import Path
import re
from urllib.parse import urlencode
from urllib.request import urlopen

ROOT = Path(__file__).resolve().parents[1]
BASE = 0x8004B400
END = 0x801539B8
ROM_SHA1 = 'eb9b273431970a6124319a8fd125f0b2cacd8966'
RAM_SHA256 = '8cfcb7b4ce2319e0ffd707120b1370cd0c68549dbba41528835e086af40e9ce4'
PROGRAM = 'extreme-g.extended.z64'


def query(endpoint, **parameters):
  if endpoint not in ('read_memory', 'list_functions', 'get_function_by_address',
                      'disassemble_function', 'get_function_xrefs'):
    raise ValueError('Only approved read-only endpoints are permitted')
  parameters['program'] = PROGRAM
  url = 'http://127.0.0.1:8089/' + endpoint + '?' + urlencode(parameters)
  with urlopen(url, timeout=60) as response:
    return response.read().decode()


def function_info(entry):
  name, address = entry
  information = query('get_function_by_address', address=f'{address:x}')
  body = re.search(r'Body: ([0-9a-f]+) - ([0-9a-f]+)', information)
  if body is None or int(body[1], 16) != address:
    raise ValueError(f'Invalid function boundary for {name}: {information}')
  return {'name': name, 'address': address, 'size': int(body[2], 16) - address + 1}


def capture(rom_path):
  rom = rom_path.read_bytes()
  if hashlib.sha1(rom).hexdigest() != ROM_SHA1:
    raise ValueError('Expected the unmodified Extreme-G USA ROM')
  directory = ROOT / '.wiswa-ci/reference'
  directory.mkdir(parents=True, exist_ok=True)
  memory = bytearray()
  for address in range(BASE, END, 0x10000):
    length = min(0x10000, END - address)
    result = json.loads(query('read_memory', address=f'{address:x}', length=length))
    block = bytes(result['data'])
    if len(block) != length:
      raise ValueError(f'Incomplete memory read at {address:#x}')
    memory.extend(block)
  if memory[:0x4A0] != rom[0x1000:0x14A0]:
    raise ValueError('Ghidra bootstrap differs from the original ROM')
  if hashlib.sha256(memory).hexdigest() != RAM_SHA256:
    raise ValueError('Ghidra code image differs from the decompressed original ROM')
  functions_text = query('list_functions')
  entries = [(name, int(address, 16)) for name, address in
             re.findall(r'^(.+) at ([0-9a-f]+)$', functions_text, re.MULTILINE)
             if BASE <= int(address, 16) < END]
  if not entries:
    raise ValueError('No game functions were returned')
  with ThreadPoolExecutor(max_workers=8) as executor:
    functions = list(executor.map(function_info, entries))
  functions.sort(key=lambda item: (item['size'], item['address']))
  counts = Counter(item['name'] for item in functions)
  for item in functions:
    symbol = re.sub(r'\W', '_', item['name'])
    item['symbol'] = (f'{symbol}_{item["address"]:08X}'
                      if counts[item['name']] > 1 else symbol)
  (directory / 'ram.bin').write_bytes(memory)
  (directory / 'functions.json').write_text(json.dumps(functions, indent=2) + '\n')
  (directory / 'provenance.json').write_text(json.dumps({
      'program': PROGRAM, 'rom_sha1': ROM_SHA1, 'base': BASE, 'end': END,
      'ram_sha256': hashlib.sha256(memory).hexdigest(),
  }, indent=2) + '\n')
  symbols = '\n'.join(f'{item["symbol"]} = 0x{item["address"]:08X}; // type:func '
                      f'size:0x{item["size"]:X}' for item in functions
                      if re.fullmatch(r'[A-Za-z_]\w*', item['symbol']))
  (directory / 'symbols.txt').write_text(symbols + '\n')
  print(f'Captured {len(memory)} bytes and {len(functions)} ROM functions')


if __name__ == '__main__':
  parser = argparse.ArgumentParser(description=__doc__)
  parser.add_argument('rom', type=Path)
  capture(parser.parse_args().rom)
