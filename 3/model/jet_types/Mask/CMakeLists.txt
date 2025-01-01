add_library(mask source/mask.cpp)

target_include_directories(mask PUBLIC include)

target_link_libraries(mask PUBLIC jet)