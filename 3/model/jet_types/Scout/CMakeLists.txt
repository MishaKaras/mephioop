add_library(scout source/scout.cpp)

target_include_directories(scout PUBLIC include /home/miklegor/oop2024/3/model/jet_types/RadioDetection/include /home/miklegor/oop2024/3/model/jet_types/Mask/include)

target_link_libraries(scout PUBLIC jet mask radio)