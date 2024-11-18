#ifndef SCOUT_HPP
#define SCOUT_HPP
#include "abstractradio.hpp"
#include "abstractmask.hpp"
#include "jet.hpp"
namespace Model {
    class RadioDetection : public ARadio, public AMask, public Jet {
        protected:
            
        public:
            void shootGun(Jet target) override;
            void shootLauncher(Jet target) override;
    };
}
#endif