#!/bin/sh
set -eu

case "$(uname -sm)" in
  'Linux x86_64') ;;
  *) printf '%s\n' 'These research toolchains require Linux x86_64.' >&2; exit 1 ;;
esac

mkdir -p .wiswa-ci/downloads .wiswa-ci/toolchains/host \
  .wiswa-ci/toolchains/sn64-0001-probe .wiswa-ci/toolchains/sn64-0006-probe \
  .wiswa-ci/toolchains/psyq-parser-probe .wiswa-ci/tmp
TMPDIR="$PWD/.wiswa-ci/tmp"
export TMPDIR

compiler_release='https://github.com/decompme/compilers/releases/download/compilers'
curl -fL --retry 2 -o .wiswa-ci/downloads/n64-sn272-0001-research.tar.gz \
  "$compiler_release/n64_sn272_0001.tar.gz"
curl -fL --retry 2 -o .wiswa-ci/downloads/n64-sn272-0006-research.tar.gz \
  "$compiler_release/n64_sn272_0006.tar.gz"
curl -fL --retry 2 -o .wiswa-ci/downloads/psyq-obj-parser-research.tar.gz \
  "$compiler_release/psyq-obj-parser.tar.gz"
curl -fL --retry 2 -o .wiswa-ci/toolchains/host/wibo-1.2.0 \
  https://github.com/decompals/wibo/releases/download/1.2.0/wibo-i686
sha256sum -c tools/sn64.sha256

tar -xzf .wiswa-ci/downloads/n64-sn272-0001-research.tar.gz \
  -C .wiswa-ci/toolchains/sn64-0001-probe
tar -xzf .wiswa-ci/downloads/n64-sn272-0006-research.tar.gz \
  -C .wiswa-ci/toolchains/sn64-0006-probe
tar -xzf .wiswa-ci/downloads/psyq-obj-parser-research.tar.gz \
  -C .wiswa-ci/toolchains/psyq-parser-probe
chmod +x .wiswa-ci/toolchains/host/wibo-1.2.0
.wiswa-ci/toolchains/host/wibo-1.2.0 --version
.wiswa-ci/toolchains/host/wibo-1.2.0 \
  .wiswa-ci/toolchains/sn64-0001-probe/cc1n64.exe -version \
  </dev/null >.wiswa-ci/sn64-0001-version.log 2>&1
.wiswa-ci/toolchains/host/wibo-1.2.0 \
  .wiswa-ci/toolchains/sn64-0006-probe/cc1n64.exe -version \
  </dev/null >.wiswa-ci/sn64-0006-version.log 2>&1
test -x .wiswa-ci/toolchains/psyq-parser-probe/psyq-obj-parser
printf '%s\n' 'SN64 research toolchains installed. CMake compiler selection is unchanged.'
