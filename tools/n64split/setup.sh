#!/bin/sh
set -eu

# Version 4 of CMake dropped compatibility with older Capstone releases.
export CMAKE_POLICY_VERSION_MINIMUM=3.5

cd "$(dirname "$0")/../.."
mkdir -p .wiswa-ci/downloads .wiswa-ci/toolchains/bin .wiswa-ci/tmp
root=$(mktemp -d "$PWD/.wiswa-ci/tmp/n64split-XXXXXXXX")
trap 'rm -rf "$root"' EXIT
prefix="$root/host"
export TMPDIR="$root"

fetch() {
  archive=".wiswa-ci/downloads/$1.tar.gz"
  if [ ! -f "$archive" ]; then
    curl -fL --retry 2 -o "$root/$1.tar.gz" "https://github.com/$2.tar.gz"
    mv "$root/$1.tar.gz" "$archive"
  fi
}

revision='81de9e5a8f0fa96686a16441d5b9f25742f4d17d'
fetch sm64tools "queueRAM/sm64tools/archive/$revision"
fetch capstone "capstone-engine/capstone/archive/refs/tags/4.0.2"
fetch libyaml "yaml/libyaml/archive/refs/tags/0.2.5"
fetch stb "nothings/stb/archive/e6afb9cbae4064da8c3e69af3ff5c4629579c1d2"
(cd .wiswa-ci/downloads && sha256sum -c ../../tools/n64split/SHA256SUMS)

for dependency in sm64tools capstone libyaml; do
  mkdir -p "$root/$dependency"
  tar -xzf ".wiswa-ci/downloads/$dependency.tar.gz" --strip-components=1 -C "$root/$dependency"
done
mkdir -p "$root/sm64tools/ext/stb"
tar -xzf .wiswa-ci/downloads/stb.tar.gz --strip-components=1 -C "$root/sm64tools/ext/stb"

# Capstone prints ADDU with a zero operand as MOVE. GNU as expands MOVE to OR.
sed -i '/^  case Mips_ADDu:$/,/^    return NULL;$/d' "$root/capstone/arch/Mips/MipsGenAsmWriter.inc"

cmake -S "$root/capstone" -B "$root/capstone-build" \
  -DCMAKE_INSTALL_PREFIX="$prefix" \
  -DCMAKE_BUILD_TYPE=Release \
  -DCMAKE_INSTALL_LIBDIR=lib -DCAPSTONE_BUILD_SHARED=OFF \
  -DCAPSTONE_BUILD_TESTS=OFF -DCAPSTONE_BUILD_CSTOOL=OFF \
  -DCAPSTONE_ARCHITECTURE_DEFAULT=OFF -DCAPSTONE_MIPS_SUPPORT=ON
cmake --build "$root/capstone-build" --parallel 2
cmake --install "$root/capstone-build"
cmake -S "$root/libyaml" -B "$root/yaml-build" \
  -DCMAKE_INSTALL_PREFIX="$prefix" \
  -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=OFF
cmake --build "$root/yaml-build" --parallel 2
cmake --install "$root/yaml-build"
C_INCLUDE_PATH="$prefix/include" LIBRARY_PATH="$prefix/lib" \
  make -C "$root/sm64tools" -j2 n64split \
    "CFLAGS=-Wall -Wextra -O2 -I./ext" "LDFLAGS=-Wl,--gc-sections"
cp "$root/sm64tools/n64split" .wiswa-ci/toolchains/bin/n64split
.wiswa-ci/toolchains/bin/n64split -V
