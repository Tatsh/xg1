# Download the pinned original compilers of the cartridge build into a directory when its stamp
# does not list the same downloads.
set(_decompals "https://github.com/decompals")
set(_compilers "https://github.com/decompme/compilers/releases/download/compilers")
set(_sgi_revision 5b07f88e77bf9d0a567f96ec473e61e59f75157d)
set(_sgi "https://raw.githubusercontent.com/calmsacibis995/irix-655-src/${_sgi_revision}")
string(APPEND _sgi "/f/root/usr/include")
set(_r4300 "${_decompals}/mips-binutils-egcs-2.9.5/releases/download/0.6")
# Each download is its file name, URL, and SHA-256 digest.
set(XG1_TOOLCHAIN_DOWNLOADS
    gcc-2.7.2-linux.tar.gz
    "${_decompals}/mips-gcc-2.7.2/releases/download/v0.1/gcc-2.7.2-linux.tar.gz"
    e09e7b53d4e47d1b7bab1f854c4498c0bffbea2553b1d7201dc3e0e983923874
    gcc-2.7.2.tar.gz
    "https://ftp.gnu.org/old-gnu/gcc/gcc-2.7.2.tar.gz"
    7cd8bce5c3aeec59a72ecc2d3d5123864a817b14cdbd0680b1a969c3bccc5da5
    binutils-2.6-linux.tar.gz
    "${_decompals}/mips-binutils-2.6/releases/download/v0.3/binutils-2.6-linux.tar.gz"
    5a612cd28344e5b410c3344ec5dcfb92d9d03947756f190cd12404055b4a624d
    binutils-2.9.5-linux.tar.gz
    "${_r4300}/mips-binutils-egcs-2.9.5-linux.tar.gz"
    54eb249ccfbc9956048de5c740ff41d6ab6137cfc3a872739e465349327bbcbf
    ido-5.3-recomp-linux.tar.gz
    "${_decompals}/ido-static-recomp/releases/download/v1.2/ido-5.3-recomp-linux.tar.gz"
    ab5c741561f80913d58c8b074771f23941a3edd312505a8ebed6d1dfeb65e506
    stdarg.h
    "${_sgi}/stdarg.h"
    27738213948f7297b3795f520f5f2d12659e22c29439cdd146a760ba8b57ee06
    stddef.h
    "${_sgi}/stddef.h"
    08f05f69e80bd536cecd99cf86d586f511340f7ba4a7f26c811489ed0b2187ad
    sgidefs.h
    "${_sgi}/sgidefs.h"
    a44b128bb9b2910e2f54da80396d17128d9c0a47b629bf8c803f2c4643386179
    n64_sn272_0001.tar.gz
    "${_compilers}/n64_sn272_0001.tar.gz"
    17c57ccd5f2305fe5445c576d4cc2c1fea681dd78b29dd3d1f15c5ca0fdf2cea
    n64_sn272_0006.tar.gz
    "${_compilers}/n64_sn272_0006.tar.gz"
    1a35a875278f38bfc285c2bd80b782cec38859dedfd925d8b8a2f1733ba9acad
    psyq-obj-parser.tar.gz
    "${_compilers}/psyq-obj-parser.tar.gz"
    353495f13f6756773cd905ba3a0743843232f95719e306fc6ee56cbf7d731a3e
    wibo
    "${_decompals}/wibo/releases/download/1.2.0/wibo-i686"
    2575d3b0a2f408b2c2b0850db56f1af5d005a138394a6774eba77b6708ecc304)

function(xg1_install_toolchains root)
  set(stamp "${root}/installed.txt")
  string(JOIN "\n" expected ${XG1_TOOLCHAIN_DOWNLOADS})
  if(EXISTS "${stamp}")
    file(READ "${stamp}" installed)
    if(installed STREQUAL expected)
      return()
    endif()
  endif()
  if(NOT CMAKE_HOST_SYSTEM_NAME STREQUAL "Linux" OR NOT CMAKE_HOST_SYSTEM_PROCESSOR STREQUAL
                                                         "x86_64")
    message(FATAL_ERROR "The original compilers require Linux x86_64.")
  endif()
  set(downloads "${root}/downloads")
  set(remaining ${XG1_TOOLCHAIN_DOWNLOADS})
  while(remaining)
    list(POP_FRONT remaining name url hash)
    message(STATUS "Downloading ${name}")
    file(DOWNLOAD "${url}" "${downloads}/${name}" EXPECTED_HASH "SHA256=${hash}" STATUS status)
    list(GET status 0 code)
    if(NOT code EQUAL 0)
      message(FATAL_ERROR "Downloading ${url} failed: ${status}")
    endif()
  endwhile()

  file(REMOVE_RECURSE "${root}/gcc-2.7.2" "${root}/binutils-2.9.5" "${root}/ido-5.3"
       "${root}/sn64-0001" "${root}/sn64-0006" "${root}/psyq-obj-parser" "${root}/source")
  file(ARCHIVE_EXTRACT INPUT "${downloads}/gcc-2.7.2-linux.tar.gz" DESTINATION "${root}/gcc-2.7.2")
  file(ARCHIVE_EXTRACT INPUT "${downloads}/binutils-2.6-linux.tar.gz"
       DESTINATION "${root}/gcc-2.7.2")
  # GCC 2.7.2 installs its freestanding headers from ginclude of the source archive.
  file(ARCHIVE_EXTRACT INPUT "${downloads}/gcc-2.7.2.tar.gz" DESTINATION "${root}/source"
       PATTERNS "gcc-2.7.2/ginclude")
  file(COPY "${root}/source/gcc-2.7.2/ginclude/" DESTINATION "${root}/gcc-2.7.2/include")
  file(REMOVE_RECURSE "${root}/source")
  file(ARCHIVE_EXTRACT INPUT "${downloads}/binutils-2.9.5-linux.tar.gz"
       DESTINATION "${root}/binutils-2.9.5")
  file(ARCHIVE_EXTRACT INPUT "${downloads}/ido-5.3-recomp-linux.tar.gz"
       DESTINATION "${root}/ido-5.3")
  file(COPY "${downloads}/stdarg.h" "${downloads}/stddef.h" "${downloads}/sgidefs.h"
       DESTINATION "${root}/ido-5.3/include")
  file(ARCHIVE_EXTRACT INPUT "${downloads}/n64_sn272_0001.tar.gz" DESTINATION "${root}/sn64-0001")
  file(ARCHIVE_EXTRACT INPUT "${downloads}/n64_sn272_0006.tar.gz" DESTINATION "${root}/sn64-0006")
  file(ARCHIVE_EXTRACT INPUT "${downloads}/psyq-obj-parser.tar.gz"
       DESTINATION "${root}/psyq-obj-parser")
  file(COPY "${downloads}/wibo" DESTINATION "${root}"
       FILE_PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE GROUP_READ GROUP_EXECUTE WORLD_READ
                        WORLD_EXECUTE)
  file(WRITE "${stamp}" "${expected}")
endfunction()
