add_executable(pack-rom main.cpp)
target_link_libraries(pack-rom PRIVATE argparse::argparse xg1_tools_common)
