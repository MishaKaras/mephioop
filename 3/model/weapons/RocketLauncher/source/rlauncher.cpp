//#include "model/weapons/RocketLauncher/include/rlauncher.hpp"
#include <rlauncher.hpp>
namespace Model {

    bool RocketLauncher::shoot(double miss_probability_rate) {
        //_ammo.first--;
        if (_ammo.first == 0)
            return false;
        else {
            _ammo.first--;
            return isHit(1 - miss_probability_rate);
        }
        // _ammo.first = (_ammo.first == 0) ? 0 : _ammo.first - 1;
        // return (_ammo.first == 0) ? false : isHit(1 - miss_probability_rate);
    }
}