#ifndef GUN_HPP
#define GUN_HPP
#include"model/weapons/Weapon/include/weapon.hpp"
namespace Model {
    class Gun : public Weapon {
        private:
            double _hit_chance;
        public:
            Gun() : Weapon(), _hit_chance(0.7) {}
            explicit Gun(double chance);
            Gun(size_t damage, double chance, double distance, double speed);

            //bool shoot(std::shared_ptr<Jet> target) override;
            void shoot(Jet& target) override;
            WeaponType getType() const override {return WeaponType::Gun; }
            bool isEmpty() override { return false; }

            [[nodiscard]] double getHitChance() const {return _hit_chance; };
    };
}
#endif