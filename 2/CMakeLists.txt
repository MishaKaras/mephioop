cmake_minimum_required(VERSION 3.16)

project(oopLab2)

set(CMAKE_CXX_STANDARD 20)

include_directories(/usr/local/include)

set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -g -Wall -Wextra -Werror")

add_compile_options(--coverage)

add_link_options(--coverage)

add_library(container src/container.cpp src/container.hpp src/io.cpp src/io.hpp)

add_library(train src/train.cpp src/train.hpp src/io.cpp src/io.hpp src/container.cpp src/container.hpp)

add_executable(tests_container tests/tests.cpp)

add_executable(tests_train tests/traintests.cpp)

target_link_libraries(tests_container container)

target_link_libraries(tests_train container train)