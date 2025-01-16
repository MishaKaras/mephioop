cmake_minimum_required(VERSION 3.20)

project(Lab3)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wextra -g")

include_directories(/usr/local/include)

add_subdirectory(model)

add_executable(main dialog/main.cpp dialog/dialog.cpp)

target_include_directories(main PUBLIC dialog)

target_link_libraries(main PUBLIC model)

add_executable(time dialog/main_2.cpp)

target_include_directories(time PUBLIC dialog)

target_link_libraries(time PUBLIC model)