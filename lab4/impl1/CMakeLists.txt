add_library(impl1 SHARED impl1.cpp)
target_include_directories(impl1 PUBLIC ${CMAKE_SOURCE_DIR}/include)
set_target_properties(impl1 PROPERTIES OUTPUT_NAME "impl1")
