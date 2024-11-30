#include "model/weapons/Weapon/include/weapon.hpp"

namespace Model {
    Weapon::Weapon(size_t damage, double distance, double speed) {
        if (distance < EPSYLON || speed < EPSYLON || damage == 0)
            throw std::invalid_argument("Parametres must be more than 0.");

        _damage = damage;
        _distance = distance;
        _fire_speed = speed;
    }
}