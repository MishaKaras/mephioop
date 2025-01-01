add_library(jet source/jet.cpp /home/miklegor/oop2024/3/model/enums/include/enums.hpp)

target_include_directories(jet PUBLIC include)

target_link_libraries(jet PUBLIC weapon)