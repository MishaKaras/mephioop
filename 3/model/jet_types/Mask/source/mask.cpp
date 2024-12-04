#include "model/jet_types/Mask/include/mask.hpp"
// #include "model/weapons/Gun/include/gun.hpp"
// #include <memory>

namespace Model {


    // void Mask::takeDamage(std::shared_ptr<Weapon> damage_source) {      // Второй вариант реализации
    //     if (damage_source->getType() == WeaponType::Gun) {
    //         std::shared_ptr<Gun> gun = std::dynamic_pointer_cast<Gun>(damage_source);
    //         for (size_t i = 0; i < gun->getFireSpeed(); i++)
    //         {
    //             if (gun->isHit(gun->getHitChance() - _gun_miss_probability_rate)) {
    //                 _health.first = std::max(size_t(0), _health.first - gun->getDamage());
    //             }
    //         }
    //     }
    //     else {
    //         for(size_t i = 0; i < damage_source->getFireSpeed(); ++i) {
    //             _health.first = std::max(size_t(0), _health.first - damage_source->getDamage());
    //         }
    //     }
    // }
}