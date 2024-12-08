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
            bool usePRO() override { return false; }
            double maskRate() override { return _mask_rate; }
            double enemyMaskDecrease() override { return _mask_decrease_rate; } 
            double gunMissProbability() override { return _gun_miss_probability_rate; }
            double proProbability() override { return 0; }
            double enemyPRODercease() override { return 0; }
            // bool shoot(WeaponType weapon, Jet &target) override;
    };
}
#endif