#!/bin/sh
set -eu

if [ "$#" -lt 1 ] || [ "$#" -gt 2 ]; then
  echo "usage: $0 <USA ROM.z64> [binutils-prefix]" >&2
  exit 2
fi
rom=$(realpath -- "$1")
digest=$(sha1sum < "$rom")
if [ "${digest%% *}" != "eb9b273431970a6124319a8fd125f0b2cacd8966" ]; then
  echo "Expected the original USA ROM in big-endian order." >&2
  exit 1
fi

config=$(dirname "$0")
scratch="$config/../../.wiswa-ci"
splitter="$scratch/toolchains/bin/n64split"
if [ ! -x "$splitter" ]; then
  sh "$config/setup.sh"
fi
output="$scratch/usa-split"
"$splitter" -c "$config/us.yaml" -o "$output" "$rom"

if [ "$#" -eq 2 ]; then
  # n64split emits D_XXXXXXXX for references outside the bootstrap.
  cross=$2
  base="$output/xg1-us"
  "${cross}as" -EB -mips3 -32 -I "$output" -o "$base.o" "$base.s"
  "${cross}nm" -u "$base.o" > "$base.undefined"
  awk '/ U D_[0-9A-F]+$/ {print $2 " = 0x" substr($2, 3) ";"}' "$base.undefined" > "$base.ld.inc"
  "${cross}ld" -EB -m elf32ebmip -e 0x8004B400 --section-start=.text8004B400=0x8004B400 \
    -o "$base.elf" "$base.o" "$base.ld.inc"
  "${cross}objcopy" -O binary -j .header "$base.elf" "$base.header"
  "${cross}objcopy" -O binary -j .text8004B400 "$base.elf" "$base.segments"
  cat "$base.header" "$base.segments" | cmp - "$rom"
  echo 'All split bytes match the input ROM.'
fi
