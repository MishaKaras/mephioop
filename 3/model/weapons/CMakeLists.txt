add_library(weapon Weapon/source/weapon.cpp Gun/source/gun.cpp RocketLauncher/source/rlauncher.cpp /home/miklegor/oop2024/3/model/enums/include/enums.hpp)

target_include_directories(weapon PUBLIC Weapon/include Gun/include RocketLauncher/include /home/miklegor/oop2024/3/model/enums/include)