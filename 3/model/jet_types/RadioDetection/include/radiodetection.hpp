#ifndef RADIODETECTION_HPP
#define RADIODETECTION_HPP
#include "abstractradio.hpp"
#include "model/Jet/include/jet.hpp"
namespace Model {
    class RadioDetection : public ARadio, public Jet {
        public:
            bool shoot(WeaponType weapon, Jet &target) override;
            JetType getType() const override { return JetType::RadioDetection; };
    };
}
#endif