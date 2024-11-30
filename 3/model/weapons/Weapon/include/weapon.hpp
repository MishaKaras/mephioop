#ifndef WEAPON_HPP
#define WEAPON_HPP
#include <iostream>
#include <memory>
#include "jet.hpp"
#include "model/enums/include/enums.hpp"
namespace Model {
    class Weapon {
        protected:
            size_t _damage;
            double _distance;
            double _fire_speed;
        public:
            Weapon() : _damage(10), _distance(300), _fire_speed(2) {}
            Weapon(size_t damage, double distance, double speed);

            //virtual bool shoot(std::shared_ptr<Jet> target) = 0;
            virtual bool shoot(Jet &target) = 0;
            [[nodiscard]] virtual WeaponType getType() const = 0;

            [[nodiscard]] size_t getDamage() {return _damage; };
            [[nodiscard]] double getDistance() {return _distance; };
            [[nodiscard]] double getFireSpeed() {return _fire_speed; };
    };
}
#endif