add_executable(sn64-compile main.cpp functionsizes.cpp)
target_link_libraries(sn64-compile PRIVATE argparse::argparse xg1_section_layout)
