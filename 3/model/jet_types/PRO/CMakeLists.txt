add_library(pro source/pro.cpp)

target_include_directories(pro PUBLIC include)

target_link_libraries(pro PUBLIC jet)