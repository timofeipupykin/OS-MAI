add_executable(program2 main.cpp)
target_include_directories(program2 PUBLIC ${CMAKE_SOURCE_DIR}/include)
target_link_libraries(program2 dl)
