#!/bin/sh
set -eu

case "$(uname -sm)" in
  'Linux x86_64') ;;
  *) printf '%s\n' 'This toolchain package requires Linux x86_64.' >&2; exit 1 ;;
esac

mkdir -p .wiswa-ci/downloads .wiswa-ci/toolchains/gcc-2.7.2/include \
  .wiswa-ci/toolchains/binutils-2.9.5 .wiswa-ci/tmp
curl -fL --retry 2 -o .wiswa-ci/downloads/gcc-2.7.2-linux.tar.gz \
  https://github.com/decompals/mips-gcc-2.7.2/releases/download/v0.1/gcc-2.7.2-linux.tar.gz
curl -fL --retry 2 -o .wiswa-ci/downloads/gcc-2.7.2-source.tar.gz \
  https://ftp.gnu.org/old-gnu/gcc/gcc-2.7.2.tar.gz
curl -fL --retry 2 -o .wiswa-ci/downloads/binutils-2.6-linux.tar.gz \
  https://github.com/decompals/mips-binutils-2.6/releases/download/v0.3/binutils-2.6-linux.tar.gz
r4300_release='https://github.com/decompals/mips-binutils-egcs-2.9.5/releases/download/0.6'
curl -fL --retry 2 -o .wiswa-ci/downloads/binutils-2.9.5-linux.tar.gz \
  "$r4300_release/mips-binutils-egcs-2.9.5-linux.tar.gz"
sha256sum -c tools/toolchain.sha256
tar -xzf .wiswa-ci/downloads/gcc-2.7.2-linux.tar.gz -C .wiswa-ci/toolchains/gcc-2.7.2
tar -xzf .wiswa-ci/downloads/gcc-2.7.2-source.tar.gz \
  -C .wiswa-ci/toolchains/gcc-2.7.2/include --strip-components=2 gcc-2.7.2/ginclude
tar -xzf .wiswa-ci/downloads/binutils-2.6-linux.tar.gz -C .wiswa-ci/toolchains/gcc-2.7.2
tar -xzf .wiswa-ci/downloads/binutils-2.9.5-linux.tar.gz -C .wiswa-ci/toolchains/binutils-2.9.5
.wiswa-ci/toolchains/gcc-2.7.2/gcc -v
.wiswa-ci/toolchains/gcc-2.7.2/as --version
.wiswa-ci/toolchains/binutils-2.9.5/as --version
./tools/setup-linker.sh
