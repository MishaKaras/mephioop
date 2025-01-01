add_library(reb source/reb.cpp)

target_include_directories(reb PUBLIC include)

target_link_libraries(reb PUBLIC jet)