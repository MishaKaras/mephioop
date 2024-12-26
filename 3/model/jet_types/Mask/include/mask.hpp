#ifndef MASK_HPP
#define MASK_HPP
#include "../../../Jet/include/jet.hpp"
#include "abstractmask.hpp"
namespace Model {
    class Mask : public Jet, public AMask {
        public:
            Mask() : Jet(), AMask() {}
            Mask(size_t health, size_t max_health, \
                 size_t speed, size_t max_speed, \
                 size_t max_guns, size_t max_rocketlaunchers, \
                 size_t guns_cnt, size_t rocketlaunchers_cnt, \
                 std::vector<std::shared_ptr<Weapon>> weapons, \
                 Coordinates coords, \
                 double detection_radius, \
                 JetType type,
                 double hit_chance_rate, \
                 double detection_radius_decrease_rate
            ) : 
            Jet(health, max_health, \
            speed, max_speed, \
            max_guns, max_rocketlaunchers, \
            guns_cnt, rocketlaunchers_cnt, \
            weapons, \
            coords, \
            detection_radius, type), AMask(hit_chance_rate, detection_radius_decrease_rate) {}

            double maskRate() override { return _mask_rate / _debuff; }       // Показатель маскировки
            double gunMissProbability() override { return _gun_miss_probability_rate / _debuff; }      // Коэффициент увеличения вероятности промаха из пушки
            //JetType getType() const override { return JetType::Mask; }
            bool usePRO() override { return false; }
            double enemyMaskDecrease() override { return 1; } 
            double proProbability() override { return 0; } 
            double enemyPRODercease() override { return 1; }
            double enemyRadioDercease() override { return 1; }
    };
}
#endif