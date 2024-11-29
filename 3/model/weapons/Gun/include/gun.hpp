#ifndef GUN_HPP
#define GUN_HPP
#include"model/weapons/Weapon/include/weapon.hpp"
namespace Model {
    class Gun : public Weapon {
        private:
            double _hit_chance = 0.7;
        public:
            bool shoot(std::shared_ptr<Jet> target) override;
            WeaponType getType() const override {return WeaponType::Gun; }

            [[nodiscard]] double getHitChance() const {return _hit_chance; };
    };
}
#endif