cmake_minimum_required(VERSION 3.20)

project(TableTests)

set(CMAKE_CXX_STANDARD 20)

include_directories(/usr/local/include )

set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -g -Wall -Wextra")

add_compile_options(--coverage)

add_link_options(--coverage)

add_library(table /home/miklegor/oop2024/3/model/table/source/table.cpp /home/miklegor/oop2024/3/model/table/include/table.hpp)

add_library(model
            /home/miklegor/oop2024/3/model/enums/include/enums.hpp
            /home/miklegor/oop2024/3/model/mission/source/mission.cpp
            /home/miklegor/oop2024/3/model/Jet/source/jet.cpp
            /home/miklegor/oop2024/3/model/unit/source/unit.cpp
            /home/miklegor/oop2024/3/model/jet_types/Mask/source/mask.cpp
            /home/miklegor/oop2024/3/model/jet_types/Mask/include/mask.hpp
            /home/miklegor/oop2024/3/model/jet_types/PRO/include/pro.hpp
            /home/miklegor/oop2024/3/model/jet_types/PRO/source/pro.cpp
            /home/miklegor/oop2024/3/model/jet_types/RadioDetection/include/radiodetection.hpp
            /home/miklegor/oop2024/3/model/jet_types/REB/include/reb.hpp
            /home/miklegor/oop2024/3/model/jet_types/Scout/include/scout.hpp
            /home/miklegor/oop2024/3/model/weapons/Weapon/source/weapon.cpp
            /home/miklegor/oop2024/3/model/weapons/Gun/source/gun.cpp
            /home/miklegor/oop2024/3/model/weapons/RocketLauncher/source/rlauncher.cpp
            )

add_executable(table_tests tabletests.cpp /home/miklegor/oop2024/3/model/table/source/table.cpp /home/miklegor/oop2024/3/model/table/include/table.hpp)

add_executable(model_tests 
                modeltests.cpp 
                /home/miklegor/oop2024/3/model/mission/source/mission.cpp
                /home/miklegor/oop2024/3/model/Jet/source/jet.cpp
                /home/miklegor/oop2024/3/model/unit/source/unit.cpp
                /home/miklegor/oop2024/3/model/jet_types/Mask/source/mask.cpp
                /home/miklegor/oop2024/3/model/jet_types/Mask/include/mask.hpp
                /home/miklegor/oop2024/3/model/jet_types/PRO/include/pro.hpp
                /home/miklegor/oop2024/3/model/jet_types/PRO/source/pro.cpp
                /home/miklegor/oop2024/3/model/jet_types/RadioDetection/include/radiodetection.hpp
                /home/miklegor/oop2024/3/model/jet_types/REB/include/reb.hpp
                /home/miklegor/oop2024/3/model/jet_types/Scout/include/scout.hpp
                /home/miklegor/oop2024/3/model/weapons/Weapon/source/weapon.cpp
                /home/miklegor/oop2024/3/model/weapons/Gun/source/gun.cpp
                /home/miklegor/oop2024/3/model/weapons/RocketLauncher/source/rlauncher.cpp)

add_executable(main
                /home/miklegor/oop2024/3/dialog/main.cpp
                /home/miklegor/oop2024/3/dialog/dialog.cpp
                /home/miklegor/oop2024/3/model/table/include/table.hpp

                /home/miklegor/oop2024/3/model/enums/include/enums.hpp
                /home/miklegor/oop2024/3/model/mission/source/mission.cpp
                /home/miklegor/oop2024/3/model/Jet/source/jet.cpp
                /home/miklegor/oop2024/3/model/unit/source/unit.cpp
                /home/miklegor/oop2024/3/model/jet_types/Mask/source/mask.cpp
                /home/miklegor/oop2024/3/model/jet_types/Mask/include/mask.hpp
                /home/miklegor/oop2024/3/model/jet_types/PRO/include/pro.hpp
                /home/miklegor/oop2024/3/model/jet_types/PRO/source/pro.cpp
                /home/miklegor/oop2024/3/model/jet_types/RadioDetection/include/radiodetection.hpp
                /home/miklegor/oop2024/3/model/jet_types/REB/include/reb.hpp
                /home/miklegor/oop2024/3/model/jet_types/Scout/include/scout.hpp
                /home/miklegor/oop2024/3/model/weapons/Weapon/source/weapon.cpp
                /home/miklegor/oop2024/3/model/weapons/Gun/source/gun.cpp
                /home/miklegor/oop2024/3/model/weapons/RocketLauncher/source/rlauncher.cpp
                )

target_include_directories(main PRIVATE
/home/miklegor/oop2024/3/model/enums/include
/home/miklegor/oop2024/3/model/Jet/include
/home/miklegor/oop2024/3/model/Jet/source
/home/miklegor/oop2024/3/model/jet_types/Mask/include
/home/miklegor/oop2024/3/model/jet_types/Mask/source
/home/miklegor/oop2024/3/model/jet_types/PRO/include
/home/miklegor/oop2024/3/model/jet_types/PRO/source
/home/miklegor/oop2024/3/model/jet_types/RadioDetection/include
/home/miklegor/oop2024/3/model/jet_types/RadioDetection/source
/home/miklegor/oop2024/3/model/jet_types/REB/include
/home/miklegor/oop2024/3/model/jet_types/Scout/include
/home/miklegor/oop2024/3/model/mission/include
/home/miklegor/oop2024/3/model/mission/source
/home/miklegor/oop2024/3/model/table/include
/home/miklegor/oop2024/3/model/table/source
/home/miklegor/oop2024/3/model/unit/include
/home/miklegor/oop2024/3/model/unit/source
/home/miklegor/oop2024/3/model/weapons/Gun/include
/home/miklegor/oop2024/3/model/weapons/Gun/source
/home/miklegor/oop2024/3/model/weapons/RocketLauncher/include
/home/miklegor/oop2024/3/model/weapons/RocketLauncher/source
/home/miklegor/oop2024/3/model/weapons/Weapon/include
/home/miklegor/oop2024/3/model/weapons/Weapon/source)

target_link_libraries(main table model)

target_link_libraries(table_tests table)

target_include_directories(model_tests PRIVATE
/home/miklegor/oop2024/3/model/enums/include
/home/miklegor/oop2024/3/model/Jet/include
/home/miklegor/oop2024/3/model/Jet/source
/home/miklegor/oop2024/3/model/jet_types/Mask/include
/home/miklegor/oop2024/3/model/jet_types/Mask/source
/home/miklegor/oop2024/3/model/jet_types/PRO/include
/home/miklegor/oop2024/3/model/jet_types/PRO/source
/home/miklegor/oop2024/3/model/jet_types/RadioDetection/include
/home/miklegor/oop2024/3/model/jet_types/RadioDetection/source
/home/miklegor/oop2024/3/model/jet_types/REB/include
/home/miklegor/oop2024/3/model/jet_types/Scout/include
/home/miklegor/oop2024/3/model/mission/include
/home/miklegor/oop2024/3/model/mission/source
/home/miklegor/oop2024/3/model/table/include
/home/miklegor/oop2024/3/model/table/source
/home/miklegor/oop2024/3/model/unit/include
/home/miklegor/oop2024/3/model/unit/source
/home/miklegor/oop2024/3/model/weapons/Gun/include
/home/miklegor/oop2024/3/model/weapons/Gun/source
/home/miklegor/oop2024/3/model/weapons/RocketLauncher/include
/home/miklegor/oop2024/3/model/weapons/RocketLauncher/source
/home/miklegor/oop2024/3/model/weapons/Weapon/include
/home/miklegor/oop2024/3/model/weapons/Weapon/source)

target_link_libraries(model_tests table)