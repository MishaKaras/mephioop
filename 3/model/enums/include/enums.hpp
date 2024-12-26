#ifndef ENUMS_HPP
#define ENUMS_HPP
#include <cmath>
#include <random>
namespace Model {

    // bool /*Weapon::*/isHit(double hitChance) {
    //     if (hitChance < 0.0 || hitChance > 1.0) {
    //         throw std::invalid_argument("Вероятность попадания должна быть в диапазоне от 0 до 1");
    //     }

    //     // Создаем генератор случайных чисел
    //     std::random_device rd;
    //     std::mt19937 gen(rd()); // Генератор случайных чисел
    //     std::uniform_int_distribution<> dis(0, 99);  // Равномерное распределение от 0 до 99

    //     // Генерируем случайное число от 0 до 99 и проверяем, попадает ли оно в диапазон попадания
    //     return dis(gen) < hitChance * 100;
    // }

    #define EPSYLON 0.000000001
    enum class JetType {
        Mask, 
        PRO, 
        REB, 
        RadioDetection, 
        Scout,
        Empty
    };

    enum class WeaponType {
        Gun = 1, 
        RocketLauncher,
        Empty
    };

    enum class Team {
        First = 1,
        Second
    };

    struct Coordinates {
        double x;
        double y;
        Coordinates(double x, double y) {
            this->x = x;
            this->y = y;
        }
        Coordinates() : x(0), y(0) {}

        double distance(const Coordinates &other_coords) const {
            return std::sqrt(std::pow(x - other_coords.x, 2) + std::pow(y - other_coords.y, 2));
        }
    };

    enum class Shape {
        Column,
        Line,
        Square
    };
}
#endif