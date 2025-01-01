add_library(radio source/radio.cpp)

target_include_directories(radio PUBLIC include)

target_link_libraries(radio PUBLIC jet)