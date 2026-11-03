#!/bin/sh
set -eu

n64split_root="$PWD/.wiswa-ci/n64split"
n64split_prefix="$PWD/.wiswa-ci/toolchains/host"
n64split_revision='81de9e5a8f0fa96686a16441d5b9f25742f4d17d'
mkdir -p .wiswa-ci/downloads .wiswa-ci/toolchains/bin .wiswa-ci/tmp
export TMPDIR="$PWD/.wiswa-ci/tmp"
curl -fL --retry 2 -o .wiswa-ci/downloads/sm64tools.tar.gz \
  "https://github.com/queueRAM/sm64tools/archive/$n64split_revision.tar.gz"
curl -fL --retry 2 -o .wiswa-ci/downloads/capstone.tar.gz \
  https://github.com/capstone-engine/capstone/archive/refs/tags/4.0.2.tar.gz
curl -fL --retry 2 -o .wiswa-ci/downloads/libyaml.tar.gz \
  https://github.com/yaml/libyaml/archive/refs/tags/0.2.5.tar.gz
curl -fL --retry 2 -o .wiswa-ci/downloads/stb.tar.gz \
  https://github.com/nothings/stb/archive/e6afb9cbae4064da8c3e69af3ff5c4629579c1d2.tar.gz
(cd .wiswa-ci/downloads && sha256sum -c ../../tools/n64split.sha256)

for dependency in sm64tools capstone libyaml; do
  mkdir -p "$n64split_root/$dependency"
  tar -xzf ".wiswa-ci/downloads/$dependency.tar.gz" --strip-components=1 \
    -C "$n64split_root/$dependency"
done
mkdir -p "$n64split_root/sm64tools/ext/stb"
tar -xzf .wiswa-ci/downloads/stb.tar.gz --strip-components=1 \
  -C "$n64split_root/sm64tools/ext/stb"

cmake -S "$n64split_root/capstone" -B "$n64split_root/capstone-build" \
  -DCMAKE_INSTALL_PREFIX="$n64split_prefix" -DCMAKE_BUILD_TYPE=Release \
  -DCMAKE_INSTALL_LIBDIR=lib -DCAPSTONE_BUILD_SHARED=OFF \
  -DCAPSTONE_BUILD_TESTS=OFF -DCAPSTONE_BUILD_CSTOOL=OFF \
  -DCAPSTONE_ARCHITECTURE_DEFAULT=OFF -DCAPSTONE_MIPS_SUPPORT=ON
cmake --build "$n64split_root/capstone-build" --parallel 2
cmake --install "$n64split_root/capstone-build"
cmake -S "$n64split_root/libyaml" -B "$n64split_root/yaml-build" \
  -DCMAKE_INSTALL_PREFIX="$n64split_prefix" -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=OFF
cmake --build "$n64split_root/yaml-build" --parallel 2
cmake --install "$n64split_root/yaml-build"
make -C "$n64split_root/sm64tools" -j2 n64split \
  "CFLAGS=-Wall -Wextra -O2 -I./ext -I$n64split_prefix/include" \
  "LDFLAGS=-L$n64split_prefix/lib -Wl,--gc-sections"
cp "$n64split_root/sm64tools/n64split" .wiswa-ci/toolchains/bin/n64split
.wiswa-ci/toolchains/bin/n64split -V
