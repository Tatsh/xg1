add_library(xg1 OBJECT common/hooks.c common/menuhooks.c common/presentation.c common/racerweapon.c
                      libultra/audio/sequence.c)
if(CMAKE_CROSSCOMPILING)
  set_source_files_properties(libultra/audio/sequence.c PROPERTIES COMPILE_OPTIONS "-Wa,-O2")
endif()
target_include_directories(xg1 PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}"
                                    "${CMAKE_CURRENT_SOURCE_DIR}/libultra/include")
