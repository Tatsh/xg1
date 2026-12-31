add_library(xg1_section_layout STATIC sectionlayout.cpp)
target_include_directories(xg1_section_layout PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(xg1_section_layout PUBLIC xg1_tools_common)

add_executable(section-layout main.cpp)
target_link_libraries(section-layout PRIVATE argparse::argparse xg1_section_layout)
