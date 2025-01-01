add_library(unit source/unit.cpp /home/miklegor/oop2024/3/model/enums/include/enums.hpp)

target_include_directories(unit PUBLIC include)

target_link_libraries(unit PUBLIC jet)