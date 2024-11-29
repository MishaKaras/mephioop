#ifndef MASK_HPP
#define MASK_HPP
#include "model/Jet/include/jet.hpp"
#include "abstractmask.hpp"
namespace Model {
    class Mask : public Jet, public AMask {
        public:
            double getDetectionRadius() const override;
            JetType getType() const override { return JetType::Mask; };
    };
}
#endif