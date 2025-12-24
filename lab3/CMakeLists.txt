cmake_minimum_required(VERSION 3.10.0)
project(lab3 VERSION 0.1.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(include)

add_executable(lab3
    main.cpp
    src/solution.cpp
)

add_executable(child1_3
    src/solution.cpp
    src/child1.cpp
)


add_executable(child2_3
    src/solution.cpp
    src/child2.cpp
)
