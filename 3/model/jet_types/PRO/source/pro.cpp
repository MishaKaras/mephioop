#include "model/jet_types/PRO/include/pro.hpp"

namespace Model {
    // void /*bool*/ PRO::takeDamage(size_t damage, WeaponType w_type) {
    //     if (w_type == WeaponType::RocketLauncher && _charges.first > 0) {
    //         // bool success = usePro();
    //         // if (success)
    //         //     return false;
    //         --_charges.first;
    //         bool miss = Weapon::isHit(_pro_probability);
    //         if (miss)
    //             return false;
    //     }
        
    //     _health.first = std::max((size_t)0, _health.first - damage);
    //     return true;
    // }

    bool PRO::usePRO() {
        if (_charges.first <= 0)
            return false;
        --_charges.first;
        return true;
    }

    // bool PRO::usePro() {
    //     bool res = false;
    //     if (_charges.first > 0) {
    //         --_charges.first;
    //         double hit_probability = static_cast<double>(rand()) / RAND_MAX;
    //         if (hit_probability <= _pro_probability)
    //             res = true;
    //     }
    //     return res;
    // }
}