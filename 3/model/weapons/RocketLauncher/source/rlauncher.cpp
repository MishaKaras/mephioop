#include "model/weapons/RocketLauncher/include/rlauncher.hpp"
namespace Model {
    //bool RocketLauncher::shoot(std::shared_ptr<Jet> target) {
    void RocketLauncher::shoot(Jet& target) {
        if (_ammo.first > 0) {
            _ammo.first--; 
            if (target.getType() == JetType::PRO) {
                bool miss = isHit(target.proProbability()) && target.usePRO();
                if (miss) 
                    return ;
            }
            target.takeDamage(_damage, WeaponType::RocketLauncher); 
            //return true;
        } else {
            std::cout << "RocketLauncher: No ammo left!" << std::endl;
           // return false;
        }

    }
}