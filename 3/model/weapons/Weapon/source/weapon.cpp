#include "model/weapons/Weapon/include/weapon.hpp"
#include <random>

namespace Model {
    Weapon::Weapon(size_t damage, size_t distance, size_t speed) {
        if (!distance || !speed || !damage)
            throw std::invalid_argument("Parametres must be more than 0.");

        _damage = damage;
        _shoot_distance = distance;
        _fire_speed = speed;
    }

    bool Weapon::isHit(double hitChance) {
        if (hitChance < 0.0 || hitChance > 1.0) {
            throw std::invalid_argument("Вероятность попадания должна быть в диапазоне от 0 до 1");
        }

        // Создаем генератор случайных чисел
        std::random_device rd;
        std::mt19937 gen(rd()); // Генератор случайных чисел
        std::uniform_int_distribution<> dis(0, 99);  // Равномерное распределение от 0 до 99

        // Генерируем случайное число от 0 до 99 и проверяем, попадает ли оно в диапазон попадания
        return dis(gen) < hitChance * 100;
    }

}