# Создание библиотеки Маскировщика
add_library(mask 
            /home/miklegor/oop2024/3/model/Jet/include/jet.hpp # Абстрактный класс Jet
            /home/miklegor/oop2024/3/model/Jet/source/jet.cpp
            /home/miklegor/oop2024/3/model/jet_types/Mask/include/abstractmask.hpp # Интерфейс Маскировщика
            /home/miklegor/oop2024/3/model/jet_types/Mask/include/mask.hpp # Маскировщик
            /home/miklegor/oop2024/3/model/jet_types/Mask/source/mask.cpp
            /home/miklegor/oop2024/3/model/enums/include/enums.hpp # Для типов
)

add_subdirectory(/home/miklegor/oop2024/3/model/weapons)

target_link_libraries(mask gun rockets)