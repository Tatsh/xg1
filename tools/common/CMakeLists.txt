add_library(xg1_tools_common STATIC cartridge.cpp elfobject.cpp fileio.cpp logging.cpp process.cpp)
target_include_directories(xg1_tools_common PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(xg1_tools_common PUBLIC fmt::fmt spdlog::spdlog)
