#ifndef SCOUT_HPP
#define SCOUT_HPP
#include "abstractradio.hpp"
#include "abstractmask.hpp"
#include <jet.hpp>
namespace Model {
    class Scout : public ARadio, public AMask, public Jet {
        protected:
            
        public:
            Scout() : Jet(), AMask(), ARadio() {}

            Scout(size_t health, size_t max_health,
                 size_t speed, size_t max_speed,
                 size_t max_guns, size_t max_rocketlaunchers,
                 size_t guns_cnt, size_t rocketlaunchers_cnt,
                 std::vector<std::shared_ptr<Weapon>> weapons,
                 Coordinates coords,
                 double detection_radius,
                 double hit_chance_rate,
                 double detection_radius_decrease_rate,
                 double mask_decrease_rate
            ) : 
            Jet(health, max_health,
            speed, max_speed,
            max_guns, max_rocketlaunchers,
            guns_cnt, rocketlaunchers_cnt,
            weapons,
            coords,
            detection_radius, JetType::Scout), AMask(hit_chance_rate, detection_radius_decrease_rate), ARadio(mask_decrease_rate) {}

            // JetType getType() const override { return JetType::Scout; }
            bool usePRO() override { return false; }
            double maskRate() override { return _mask_rate / _debuff; }
            double enemyMaskDecrease() override { return _mask_decrease_rate / _debuff; } 
            double gunMissProbability() override { return _gun_miss_probability_rate / _debuff; }
            double proProbability() override { return 0; }
            double enemyPRODercease() override { return 0; }
            double enemyRadioDecrease() override { return 1; }
    };
}
#endif