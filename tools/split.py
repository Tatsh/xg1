"""Split the captured XG1 memory image at verified function boundaries."""

import json
import hashlib
from pathlib import Path
import subprocess
import sys

import yaml

ROOT = Path(__file__).resolve().parents[1]
BASE = 0x8004B400


def make_segments(functions, size):
  segments = []
  position = 0
  for function in sorted(functions, key=lambda item: item['address']):
    start = function['address'] - BASE
    end = start + function['size']
    if start < position or end > size or function['size'] <= 0:
      raise ValueError(f'Overlapping or invalid function boundary: {function}')
    if start > position:
      segments.append([position, 'bin', f'data_{position:06X}'])
    segments.append({'name': f'function_{function["address"]:08X}', 'type': 'code',
                     'start': start, 'vram': function['address'],
                     'subsegments': [[start, 'asm', f'{function["address"]:08X}']]})
    position = end
  if position < size:
    segments.append([position, 'bin', f'data_{position:06X}'])
  segments.append([size])
  return segments


def main():
  reference = ROOT / '.wiswa-ci/reference'
  image = (reference / 'ram.bin').read_bytes()
  functions = json.loads((reference / 'functions.json').read_text())
  config = yaml.safe_load((ROOT / 'tools/splat/us.yaml').read_text())
  config['sha1'] = hashlib.sha1(image).hexdigest()
  config['segments'] = make_segments(functions, len(image))
  output = ROOT / '.wiswa-ci/splat/us.yaml'
  output.parent.mkdir(parents=True, exist_ok=True)
  output.write_text(yaml.safe_dump(config, sort_keys=False))
  subprocess.run([sys.executable, '-m', 'splat', 'split', str(output)], cwd=ROOT, check=True)


if __name__ == '__main__':
  main()
