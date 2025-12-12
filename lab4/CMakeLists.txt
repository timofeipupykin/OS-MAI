cmake_minimum_required(VERSION 3.10.0)
project(lab4 VERSION 0.1.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# include_directories(include)

add_subdirectory(impl1)
add_subdirectory(impl2)
add_subdirectory(program1)
add_subdirectory(program2)
