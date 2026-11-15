set(CMAKE_SYSTEM_NAME Generic)
set(CMAKE_SYSTEM_PROCESSOR mips)
set(XG1_LIBDRAGON_BUILD ON CACHE BOOL "Build the runnable ROM with libdragon GCC only" FORCE)
set(CMAKE_TRY_COMPILE_PLATFORM_VARIABLES N64_INST)

if(DEFINED ENV{N64_INST})
  set(N64_INST "$ENV{N64_INST}" CACHE PATH "Libdragon cross-toolchain root")
endif()
if(NOT CMAKE_C_COMPILER)
  find_program(CMAKE_C_COMPILER NAMES mips64-libdragon-elf-gcc mips64-elf-gcc
    PATHS "${N64_INST}/bin" "${CMAKE_CURRENT_LIST_DIR}/../.wiswa-ci/toolchains/n64/opt/libdragon/bin"
    REQUIRED)
endif()
set(CMAKE_ASM_COMPILER "${CMAKE_C_COMPILER}")
# The original compilers did not set errno for square roots, exploit undefined overflow, aliasing,
# or null dereferences, or replace loops with library calls, and the game relies on that.
set(CMAKE_C_FLAGS_INIT
  "-march=vr4300 -mtune=vr4300 -mabi=32 -mno-abicalls -fno-pic -ffreestanding -G0 -O2 \
-fno-common -fno-strict-aliasing -fwrapv -fno-delete-null-pointer-checks -fno-math-errno \
-fno-tree-loop-distribute-patterns -fno-asynchronous-unwind-tables")
# The hand-written exception and monitor code saves 64-bit registers with doubleword instructions.
set(CMAKE_ASM_FLAGS_INIT
  "-march=vr4300 -mabi=32 -mno-abicalls -fno-pic -G0 -Wa,--defsym,XG1_GP64=1")
set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)
set(CMAKE_FIND_ROOT_PATH_MODE_PROGRAM NEVER)
set(CMAKE_FIND_ROOT_PATH_MODE_LIBRARY ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_INCLUDE ONLY)
