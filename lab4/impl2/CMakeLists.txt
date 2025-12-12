add_library(impl2 SHARED impl2.cpp)
target_include_directories(impl2 PUBLIC ${CMAKE_SOURCE_DIR}/include)
set_target_properties(impl2 PROPERTIES OUTPUT_NAME "impl2")
