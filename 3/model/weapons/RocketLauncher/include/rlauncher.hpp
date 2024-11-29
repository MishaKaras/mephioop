#ifndef RLAUNCHER_HPP
#define RLAUNCHER_HPP
#include "weapon.hpp"
namespace Model {
    class RocketLauncher : Weapon{
        private:
            std::pair<size_t, size_t> _ammo;
        public:
            bool shoot(std::shared_ptr<Jet> target) override;
            WeaponType getType() const override {return WeaponType::RocketLauncher; }

            [[nodiscard]] size_t getCurrentAmmo() const { return _ammo.first; };
            [[nodiscard]] size_t getMaxAmmo() const {return _ammo.second; };

    };
}
#endif