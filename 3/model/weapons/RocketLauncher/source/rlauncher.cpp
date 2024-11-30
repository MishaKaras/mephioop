#include "model/weapons/RocketLauncher/include/rlauncher.hpp"
namespace Model {
    //bool RocketLauncher::shoot(std::shared_ptr<Jet> target) {
    bool RocketLauncher::shoot(Jet& target) {
        if (_ammo.first > 0) {
            _ammo.first--; 
            std::cout << "RocketLauncher: Firing at target!" << std::endl;
            target.takeDamage(_damage); 
            return true;
        } else {
            std::cout << "RocketLauncher: No ammo left!" << std::endl;
            return false;
        }

    }
}