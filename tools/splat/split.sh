#!/bin/sh
set -eu

if [ "$#" -lt 2 ] || [ "$#" -gt 3 ]; then
  echo "usage: $0 <USA ROM.z64> <output directory> [binutils-prefix]" >&2
  exit 2
fi
rom=$(realpath -- "$1")
digest=$(sha1sum < "$rom")
if [ "${digest%% *}" != "eb9b273431970a6124319a8fd125f0b2cacd8966" ]; then
  echo "Expected the original USA ROM in big-endian order." >&2
  exit 1
fi

config=$(realpath -- "$(dirname "$0")/us.yaml")
mkdir -p "$2"
output=$(realpath -- "$2")
python="$output/venv/bin/python"
if [ ! -x "$python" ]; then
  python3 -m venv "$output/venv"
  "$python" -m pip install --quiet 'splat64[mips]==0.50.1'
fi
# Splat resolves base_path against the directory of the first configuration.
printf 'options:\n  base_path: .\n  target_path: %s\n' "$rom" > "$output/paths.yaml"
"$python" -m splat split "$output/paths.yaml" "$config"

if [ "$#" -eq 3 ]; then
  cross=$3
  base="$output/build/xg1-us"
  mkdir -p "$output/build/asm" "$output/build/assets"
  for source in "$output"/asm/*.s; do
    "${cross}as" -EB -march=vr4300 -mabi=32 -I "$output/include" \
      -o "$output/build/asm/${source##*/}.o" "$source"
  done
  for asset in "$output"/assets/*.bin; do
    (cd "$output/assets" && "${cross}objcopy" -I binary -O elf32-bigmips \
      "${asset##*/}" "$output/build/assets/${asset##*/}.o")
  done
  (cd "$output" && "${cross}ld" -T xg1-us.ld -T undefined_syms_auto.txt \
    -T undefined_funcs_auto.txt -Map "$base.map" -o "$base.elf")
  "${cross}objcopy" -O binary "$base.elf" "$base.z64"
  cmp "$base.z64" "$rom"
  echo 'All split bytes match the input ROM.'
fi
