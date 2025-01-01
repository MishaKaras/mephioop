#ifndef GUN_HPP
#define GUN_HPP
//#include "../../Weapon/include/weapon.hpp"
#include <weapon.hpp>
namespace Model {
    class Gun : public Weapon {
        private:
            double _hit_chance;
        public:
            Gun() : Weapon(), _hit_chance(0.7) { _type = WeaponType::Gun; }
            explicit Gun(double chance);
            Gun(size_t damage, double chance, size_t distance, size_t speed);

            //void shoot(std::shared_ptr<Jet> target) override;
            bool shoot(double miss_probability_rate) override;
            //WeaponType getType() const override {return WeaponType::Gun; }
            bool isEmpty() override { return false; }

            [[nodiscard]] double getHitChance() const {return _hit_chance; };
    };
}
#endif