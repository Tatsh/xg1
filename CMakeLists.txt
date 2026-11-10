cmake_minimum_required(VERSION 3.25)
project(xg1 VERSION 0.0.0 LANGUAGES C ASM)

if(CMAKE_CROSSCOMPILING)
  set(CMAKE_AR "${PROJECT_SOURCE_DIR}/.wiswa-ci/toolchains/binutils-2.9.5/ar")
  set(CMAKE_ASM_COMPILE_OBJECT
      "<CMAKE_ASM_COMPILER> <DEFINES> <INCLUDES> <FLAGS> -o <OBJECT> <SOURCE>")
endif()

set(CMAKE_C_STANDARD 90)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

add_subdirectory(src)
