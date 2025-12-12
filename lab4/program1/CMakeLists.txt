add_executable(program1 main.cpp)
target_include_directories(program1 PUBLIC ${CMAKE_SOURCE_DIR}/lab4/include)
target_link_libraries(program1 impl1)
