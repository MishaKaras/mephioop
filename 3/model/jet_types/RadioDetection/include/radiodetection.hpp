#ifndef RADIODETECTION_HPP
#define RADIODETECTION_HPP
#include "abstractradio.hpp"
#include "model/Jet/include/jet.hpp"
namespace Model {
    class RadioDetection : public ARadio, public Jet {
        public:
            RadioDetection() : Jet(), ARadio() {}
            RadioDetection(size_t health, size_t max_health, \
            size_t speed, size_t max_speed, \
            size_t max_guns, size_t max_rocketlaunchers, \
            size_t guns_cnt, size_t rocketlaunchers_cnt, \
            std::vector<std::shared_ptr<Weapon>> &weapons, \
            Coordinates coords, \
            double detection_radius, \
            double mask_rate) : 
            Jet(health, max_health, \
            speed, max_speed, \
            max_guns, max_rocketlaunchers, \
            guns_cnt, rocketlaunchers_cnt, \
            weapons, \
            coords, \
            detection_radius), 
            ARadio(mask_rate) {}

            bool shoot(WeaponType weapon, Jet &target) override;
            JetType getType() const override { return JetType::RadioDetection; }
            bool usePRO() override { return false; }
            double enemyMask() override { return 1; }
            double enemyMaskDecrease() override { return _mask_decrease_rate; }
            double gunMissProbability() override { return 1; }
            double proProbability() override { return 0; }
            double enemyPRODercease() override { return 1; }
    };
}
#endif