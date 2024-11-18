#ifndef RADIODETECTION_HPP
#define RADIODETECTION_HPP
#include "abstractradio.hpp"
#include "jet.hpp"
namespace Model {
    class RadioDetection : public ARadio, public Jet {
        public:
            void shootGun(Jet target) override;
            void shootLauncher(Jet target) override;
    };
}
#endif