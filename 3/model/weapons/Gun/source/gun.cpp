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
    bool Gun::shoot(Jet& target) {
        double hit_probability = static_cast<double>(rand()) / RAND_MAX;
        if (hit_probability <= _hit_chance) {
            //std::cout << "Gun: Hitting target!" << std::endl;
            target.takeDamage(_damage);
            return true;
        } else {
            //std::cout << "Gun: Missed!" << std::endl;
            return false;
        }
    }
}