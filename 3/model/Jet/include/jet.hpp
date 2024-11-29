#ifndef JET_HPP
#define JET_HPP
#include <iostream>
#include <vector>
#include <memory>
#include "enums.hpp"
#include "weapon.hpp"
namespace Model {
    class Jet {
        protected:
            std::pair<size_t, size_t> _health;
            std::pair<size_t, size_t> _speed;
            std::pair<size_t, size_t> _guns_cnt;
            std::pair<size_t, size_t> _rocketlaunchers_cnt;
            double _detection_radius;
            std::vector<std::shared_ptr<Weapon>> _weapons;
        public:
            [[nodiscard]] virtual JetType getType() const = 0;
            virtual void takeDamage(size_t damage);
            // virtual void shootGun(Jet target) = 0;
            // virtual void shootLauncher(Jet target) = 0;
            virtual bool shoot(WeaponType weapon, Jet &target);
            virtual void addWeapon(std::shared_ptr<Weapon> weapon);
            int attackRadius() const;
            virtual ~Jet() = default;
            

            [[nodiscard]] virtual double getDetectionRadius() const {return _detection_radius; };
            std::vector<std::shared_ptr<Weapon>> getWeaponList() const {return _weapons;};
            [[nodiscard]] size_t getHealth() const {return _health.first; };
            [[nodiscard]] size_t getMaxHealth() const {return _health.second; };
            [[nodiscard]] size_t getSpeed() const {return _speed.first; };
            [[nodiscard]] size_t getMaxSpeed() const {return _speed.second; };
            [[nodiscard]] size_t getGunsAmount() const {return _guns_cnt.first; };
            [[nodiscard]] size_t getMaxGunsAmount() const {return _guns_cnt.second; };
            [[nodiscard]] size_t getRocketLaunchersAmount() const {return _rocketlaunchers_cnt.first; };
            [[nodiscard]] size_t getMaxRocketLaunchersAmount() const {return _rocketlaunchers_cnt.second; };
            
    };
    
}
#endif