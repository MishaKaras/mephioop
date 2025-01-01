//#include "model/weapons/Gun/include/gun.hpp"
#include <gun.hpp>

namespace Model {
    Gun::Gun(double chance) : Weapon() {
        if (chance < 0 || chance > 1)
            throw std::invalid_argument("Invalid hit chance.");
        _hit_chance = chance;
        _type = WeaponType::Gun;
    }

    Gun::Gun(size_t damage, double chance, size_t distance, size_t speed) : Weapon(damage, distance, speed, WeaponType::Gun) {
        if (chance < 0 || chance > 1)
            throw std::invalid_argument("Invalid hit chance.");
        _hit_chance = chance;
    }

    // void Gun::shoot(std::shared_ptr<Jet> target) {
    //         if (isHit(_hit_chance * target->gunMissProbability())) {
    //             std::cout << "Gun: Hitting target!" << std::endl;
    //             target->takeDamage(_damage);
    //         } else {
    //             std::cout << "Gun: Missed!" << std::endl;
    //         }
    // }

    bool Gun::shoot(double miss_probability_rate) {
        return isHit(_hit_chance * miss_probability_rate);
    }
}