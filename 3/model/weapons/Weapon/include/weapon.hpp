#ifndef WEAPON_HPP
#define WEAPON_HPP
#include <iostream>
#include <memory>
//#include "../../../Jet/include/jet.hpp"
//#include "../../../enums/include/enums.hpp"
#include <enums.hpp>

namespace Model {

    class Weapon {
        protected:
            size_t _damage;
            size_t _shoot_distance;
            size_t _fire_speed;
            WeaponType _type;
        public:
            Weapon() : _damage(10), _shoot_distance(300), _fire_speed(2), _type(WeaponType::Empty) {}
            Weapon(size_t damage, size_t distance, size_t speed, WeaponType type);

            virtual bool shoot(double miss_probability_rate) = 0;
            //[[nodiscard]] virtual WeaponType getType() const = 0;
            [[nodiscard]] WeaponType getType() { return _type; }
            virtual bool isEmpty() = 0;
            
            static bool isHit(double hitChance);
            static WeaponType randomWeaponType();

            [[nodiscard]] size_t getDamage() {return _damage; };
            [[nodiscard]] size_t getDistance() {return _shoot_distance; };
            [[nodiscard]] size_t getFireSpeed() {return _fire_speed; };
    };
}
#endif