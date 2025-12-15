cmake_minimum_required(VERSION 3.10.0)
project(cp VERSION 0.1.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(include)

add_executable(cp
    main.cpp
    src/BestFitAllocator.cpp
    src/BuddyAllocator.cpp
    src/STLAllocator.cpp
)

