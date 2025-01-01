add_library(mission source/mission.cpp /home/miklegor/oop2024/3/model/enums/include/enums.hpp )

target_include_directories(mission PUBLIC include /home/miklegor/oop2024/3/model/enums/include /home/miklegor/oop2024/3/model/unit/include /home/miklegor/oop2024/3/model/jet_types/REB/include /home/miklegor/oop2024/3/model/table/include)

target_link_libraries(mission PUBLIC unit reb table)