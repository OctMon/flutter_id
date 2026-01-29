cmake_minimum_required(VERSION 3.10)
set(PROJECT_NAME "flutter_id")
project(${PROJECT_NAME} LANGUAGES CXX)

set(PLUGIN_NAME "flutter_id_plugin")

add_library(${PLUGIN_NAME} SHARED
  "flutter_id_plugin.cc"
)

apply_standard_settings(${PLUGIN_NAME})
target_compile_definitions(${PLUGIN_NAME} PRIVATE FLUTTER_PLUGIN_IMPL)
target_include_directories(${PLUGIN_NAME} INTERFACE
  "${CMAKE_CURRENT_SOURCE_DIR}/include")
target_link_libraries(${PLUGIN_NAME} PRIVATE flutter)

# List of absolute paths to libraries that should be bundled with the plugin.
set(flutter_id_bundled_libraries
  ""
  PARENT_SCOPE
)
