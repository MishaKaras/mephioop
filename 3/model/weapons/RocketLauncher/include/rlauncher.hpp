#ifndef RLAUNCHER_HPP
#define RLAUNCHER_HPP
//#include "../../Weapon/include/weapon.hpp"
#include <weapon.hpp>
namespace Model {
    class RocketLauncher : Weapon{
        private:
            std::pair<size_t, size_t> _ammo;
        public:
            RocketLauncher() : Weapon(), _ammo({0, 0}) {}
            RocketLauncher(size_t damage, double distance, double speed, size_t ammo) : \
            Weapon(damage, distance, speed, WeaponType::RocketLauncher), _ammo({ammo, ammo}) {}
            
            //void shoot(std::shared_ptr<Jet> target) override;
            bool shoot(double miss_probability_rate) override;
            //void shoot(Jet& target) override;
           // WeaponType getType() const override {return WeaponType::RocketLauncher; }
            bool isEmpty() override { return _ammo.first <= 0; }

            [[nodiscard]] size_t getCurrentAmmo() const { return _ammo.first; };
            [[nodiscard]] size_t getMaxAmmo() const {return _ammo.second; };

    };
}
#endif