find_package(Catch2 2 REQUIRED)

add_executable(tests_container tests.cpp)

target_link_libraries(tests_container container Catch2::Catch2)