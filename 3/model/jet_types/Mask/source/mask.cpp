#include "model/jet_types/Mask/include/mask.hpp"
#include "model/weapons/Gun/include/gun.hpp"
#include <memory>

namespace Model {
    
    Mask::Mask(size_t health, size_t max_health, \
    size_t speed, size_t max_speed, \
    size_t max_guns, size_t max_rocketlaunchers, \
    size_t guns_cnt, size_t rocketlaunchers_cnt, \
    std::vector<std::shared_ptr<Weapon>> weapons, \
    Coordinates coords, \
    double detection_radius, \
    double hit_chance_rate, \
    double detection_radius_decrease_rate) 
    {

    }

    bool Mask::takeDamage(size_t damage, WeaponType w_type) {
        if (w_type == WeaponType::Gun) {
            
        }

    }

    void Mask::takeDamage(std::shared_ptr<Weapon> damage_source) {      // Второй вариант реализации
        if (damage_source->getType() == WeaponType::Gun) {
            std::shared_ptr<Gun> gun = std::dynamic_pointer_cast<Gun>(damage_source);
            for (size_t i = 0; i < gun->getFireSpeed(); i++)
            {
                if (gun->isHit(gun->getHitChance() - _gun_miss_probability_rate)) {
                    _health.first = std::max(size_t(0), _health.first - gun->getDamage());
                }
            }
        }
        else {
            for(size_t i = 0; i < damage_source->getFireSpeed(); ++i) {
                _health.first = std::max(size_t(0), _health.first - damage_source->getDamage());
            }
        }
    }
}