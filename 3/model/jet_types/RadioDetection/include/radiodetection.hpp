#ifndef RADIODETECTION_HPP
#define RADIODETECTION_HPP
#include "abstractradio.hpp"
#include "jet.hpp"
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
            double mask_decrease_rate) : 
            Jet(health, max_health, \
            speed, max_speed, \
            max_guns, max_rocketlaunchers, \
            guns_cnt, rocketlaunchers_cnt, \
            weapons, \
            coords, \
            detection_radius,
            JetType::RadioDetection), 
            ARadio(mask_decrease_rate) {}

            
            bool usePRO() override { return false; }
            double maskRate() override { return 1; }
            double enemyMaskDecrease() override { return _mask_decrease_rate / _debuff; }
            double gunMissProbability() override { return 1; }
            double proProbability() override { return 0; }
            double enemyPRODercease() override { return 1; }
            double enemyRadioDecrease() override { return 1; }
    };
}
#endif