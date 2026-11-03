add_library(xg1 OBJECT common/hooks.c common/presentation.c)
target_include_directories(xg1 PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}"
                                    "${CMAKE_CURRENT_SOURCE_DIR}/libultra/include")
