#!/bin/sh
set -eu

case "$(uname -sm)" in
  'Linux x86_64') ;;
  *) printf '%s\n' 'This toolchain package requires Linux x86_64.' >&2; exit 1 ;;
esac

mkdir -p .wiswa-ci/downloads/ido-include .wiswa-ci/toolchains/ido-5.3/include
curl -fL --retry 2 -o .wiswa-ci/downloads/ido-5.3-recomp-linux.tar.gz \
  https://github.com/decompals/ido-static-recomp/releases/download/v1.2/ido-5.3-recomp-linux.tar.gz
sgi_headers_url=https://raw.githubusercontent.com/calmsacibis995/irix-655-src
sgi_headers_revision=5b07f88e77bf9d0a567f96ec473e61e59f75157d
for header in stdarg.h stddef.h sgidefs.h; do
  curl -fL --retry 2 -o ".wiswa-ci/downloads/ido-include/$header" \
    "$sgi_headers_url/$sgi_headers_revision/f/root/usr/include/$header"
done
sha256sum -c tools/ido.sha256
tar -xzf .wiswa-ci/downloads/ido-5.3-recomp-linux.tar.gz -C .wiswa-ci/toolchains/ido-5.3
cp .wiswa-ci/downloads/ido-include/stdarg.h .wiswa-ci/toolchains/ido-5.3/include/
cp .wiswa-ci/downloads/ido-include/stddef.h .wiswa-ci/toolchains/ido-5.3/include/
cp .wiswa-ci/downloads/ido-include/sgidefs.h .wiswa-ci/toolchains/ido-5.3/include/
test -x .wiswa-ci/toolchains/ido-5.3/cc
