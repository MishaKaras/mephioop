#ifndef WEAPON_HPP
#define WEAPON_HPP
#include <iostream>
#include <memory>
#include "jet.hpp"
#include "model/enums/include/enums.hpp"
namespace Model {

    // class IWeapon {
    //     public:
    //         virtual bool shoot(Jet &target) = 0;
    //         [[nodiscard]] virtual WeaponType getType() const = 0;
    // };

    class Weapon {
        protected:
            size_t _damage;
            size_t _shoot_distance;
            size_t /*double*/ _fire_speed;
        public:
            Weapon() : _damage(10), _shoot_distance(300), _fire_speed(2) {}
            Weapon(size_t damage, size_t distance, size_t speed);

            //virtual bool shoot(std::shared_ptr<Jet> target) = 0;
            virtual void shoot(Jet &target) = 0;
            [[nodiscard]] virtual WeaponType getType() const = 0;
            virtual bool isEmpty() = 0;
            //bool shoot(Jet &target) override;
            //[[nodiscard]] WeaponType getType() const override;
            
            static bool isHit(double hitChance);
            static WeaponType randomWeaponType();

            [[nodiscard]] size_t getDamage() {return _damage; };
            [[nodiscard]] size_t getDistance() {return _shoot_distance; };
            [[nodiscard]] size_t /*double*/ getFireSpeed() {return _fire_speed; };
    };
}
#endif