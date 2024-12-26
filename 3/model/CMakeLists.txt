add_library(gun 
            /home/miklegor/oop2024/3/model/weapons/Weapon/include/weapon.hpp # Абстрактный класс Оружия
            /home/miklegor/oop2024/3/model/weapons/Weapon/source/weapon.cpp
            /home/miklegor/oop2024/3/model/weapons/Gun/include/gun.hpp # Класс Пушки
            /home/miklegor/oop2024/3/model/weapons/Gun/source/gun.cpp
            /home/miklegor/oop2024/3/model/enums/include/enums.hpp # Для типов
            ) 

add_library(rockets
            /home/miklegor/oop2024/3/model/weapons/Weapon/include/weapon.hpp # Абстрактный класс Оружия
            /home/miklegor/oop2024/3/model/weapons/Weapon/source/weapon.cpp
            /home/miklegor/oop2024/3/model/weapons/RocketLauncher/include/rlauncher.hpp # Класс Ракетной установки
            /home/miklegor/oop2024/3/model/weapons/RocketLauncher/source/rlauncher.cpp
            /home/miklegor/oop2024/3/model/enums/include/enums.hpp # Для типов
            ) 