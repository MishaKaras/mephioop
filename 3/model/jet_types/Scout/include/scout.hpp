#ifndef SCOUT_HPP
#define SCOUT_HPP
#include "abstractradio.hpp"
#include "abstractmask.hpp"
#include "model/Jet/include/jet.hpp"
namespace Model {
    class Scout : public ARadio, public AMask, public Jet {
        protected:
            
        public:
            JetType getType() const override { return JetType::Scout; };
            bool shoot(WeaponType weapon, Jet &target) override;
    };
}
#endif