
cmake_minimum_required(VERSION 3.20)

project(Get_There_as_Fast_as_Possible_Lab)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

FetchContent_Declare(
        Catch2
        GIT_REPOSITORY https://github.com/catchorg/Catch2.git
        GIT_TAG v3.8.1
)

FetchContent_MakeAvailable(Catch2)

add_executable(Get_There_as_Fast_as_Possible_Lab
        main.cpp
)

add_executable(Dijkstra_Tests
        test.cpp
)

target_link_libraries(Dijkstra_Tests
        PRIVATE Catch2::Catch2WithMain
)
