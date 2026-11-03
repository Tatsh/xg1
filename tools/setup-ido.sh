#!/bin/sh
set -eu

case "$(uname -sm)" in
  'Linux x86_64') ;;
  *) printf '%s\n' 'This toolchain package requires Linux x86_64.' >&2; exit 1 ;;
esac

mkdir -p .wiswa-ci/downloads .wiswa-ci/toolchains/ido-5.3
curl -fL --retry 2 -o .wiswa-ci/downloads/ido-5.3-recomp-linux.tar.gz \
  https://github.com/decompals/ido-static-recomp/releases/download/v1.2/ido-5.3-recomp-linux.tar.gz
sha256sum -c tools/ido.sha256
tar -xzf .wiswa-ci/downloads/ido-5.3-recomp-linux.tar.gz -C .wiswa-ci/toolchains/ido-5.3
test -x .wiswa-ci/toolchains/ido-5.3/cc
