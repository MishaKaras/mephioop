#include "model/weapons/Gun/include/gun.hpp"

namespace Model {
    Gun::Gun(double chance) : Weapon() {
        if (chance < 0 || chance > 1)
            throw std::invalid_argument("Invalid hit chance.");
        _hit_chance = chance;
    }

    Gun::Gun(size_t damage, double chance, double distance, double speed) : Weapon(damage, distance, speed) {
        if (chance < 0 || chance > 1)
            throw std::invalid_argument("Invalid hit chance.");
        _hit_chance = chance;
    }

    //bool Gun::shoot(std::shared_ptr<Jet> target) {
    void Gun::shoot(Jet& target) {
        //double real_chance = (target.getType() == JetType::Mask) ? _hit_chance - dynamic_cast<> : 
        for (size_t i = 0; i < _fire_speed; ++i) {
            if (isHit(_hit_chance)) {
                std::cout << "Gun: Hitting target!" << std::endl;
                target.takeDamage(_damage, WeaponType::Gun);
                //return true;
            } else {
                std::cout << "Gun: Missed!" << std::endl;
                //return false;
            }
        }
    }

    void Gun::shoot(Jet& target) {

    }
}