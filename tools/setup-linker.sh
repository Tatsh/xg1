#!/bin/sh
set -eu

mkdir -p .wiswa-ci/downloads .wiswa-ci/binutils-2.45-build .wiswa-ci/toolchains/bin .wiswa-ci/tmp
TMPDIR="$PWD/.wiswa-ci/tmp"
export TMPDIR

if [ ! -f .wiswa-ci/downloads/binutils-2.45.tar.xz ]; then
  curl -fL --retry 2 -o .wiswa-ci/downloads/binutils-2.45.tar.xz \
    https://ftp.gnu.org/gnu/binutils/binutils-2.45.tar.xz
fi
sha256sum -c tools/linker.sha256
tar -xJf .wiswa-ci/downloads/binutils-2.45.tar.xz -C .wiswa-ci
if [ ! -f .wiswa-ci/binutils-2.45-build/Makefile ]; then
  (
    cd .wiswa-ci/binutils-2.45-build
    ../binutils-2.45/configure --target=mips-elf --disable-nls --disable-werror \
      --disable-shared --disable-gas --disable-binutils --disable-gdb --disable-sim \
      --disable-gprof --disable-gprofng --disable-gold --without-debuginfod
  )
fi
make -C .wiswa-ci/binutils-2.45-build -j2 all-ld
install -m 755 .wiswa-ci/binutils-2.45-build/ld/ld-new .wiswa-ci/toolchains/bin/mips-ld
.wiswa-ci/toolchains/bin/mips-ld -V
