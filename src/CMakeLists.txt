include("${PROJECT_SOURCE_DIR}/cmake/libraries.cmake")

add_subdirectory(common)
add_subdirectory(n64)

get_property(libraries GLOBAL PROPERTY XG1_LIBRARIES)
add_custom_target(xg1 ALL DEPENDS ${libraries})

if(CMAKE_CROSSCOMPILING AND NOT XG1_LIBDRAGON_BUILD)
  get_property(ido_object_map GLOBAL PROPERTY XG1_IDO_OBJECT_MAP)
  file(GENERATE OUTPUT "${CMAKE_BINARY_DIR}/ido-objects.json"
       CONTENT "${ido_object_map}\n")
endif()
