set(CMAKE_SYSTEM_NAME Generic)
set(CMAKE_SYSTEM_PROCESSOR mips)

# A test compile runs in a separate binary directory and receives the directory of the main build.
if(NOT XG1_TOOLCHAINS)
  set(XG1_TOOLCHAINS "${CMAKE_BINARY_DIR}/toolchains"
      CACHE PATH "Directory of the pinned original compilers, downloaded when incomplete.")
endif()
set(CMAKE_TRY_COMPILE_PLATFORM_VARIABLES XG1_TOOLCHAINS)
include("${CMAKE_CURRENT_LIST_DIR}/toolchains.cmake")
xg1_install_toolchains("${XG1_TOOLCHAINS}")
set(XG1_GCC_ROOT "${XG1_TOOLCHAINS}/gcc-2.7.2")

find_program(CMAKE_C_COMPILER NAMES gcc PATHS "${XG1_GCC_ROOT}" NO_DEFAULT_PATH REQUIRED)
set(CMAKE_ASM_COMPILER "${XG1_TOOLCHAINS}/binutils-2.9.5/as")
set(CMAKE_AR "${XG1_TOOLCHAINS}/binutils-2.9.5/ar" CACHE FILEPATH "MIPS archive tool." FORCE)
# The archive tool provides ar without a separate ranlib executable.
set(CMAKE_C_ARCHIVE_FINISH "<CMAKE_AR> s <TARGET>")
set(CMAKE_C_FLAGS_INIT
    "-B${XG1_GCC_ROOT}/ -pipe -mips2 -mgp32 -mfp32 -G0 -mno-abicalls -fno-pic -O2 -Wa,-g")
set(CMAKE_ASM_FLAGS_INIT "-EB -32 -mips3")
set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)
# CMake scans dependencies for Makefiles because GCC 2.7 lacks -MT and -MF.
set(CMAKE_DEPENDS_USE_COMPILER FALSE)
set(CMAKE_FIND_ROOT_PATH_MODE_PROGRAM NEVER)
set(CMAKE_FIND_ROOT_PATH_MODE_LIBRARY ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_INCLUDE ONLY)
