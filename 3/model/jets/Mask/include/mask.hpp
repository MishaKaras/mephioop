#ifndef MASK_HPP
#define MASK_HPP
#include "jet.hpp"
#include "abstractmask.hpp"
namespace Model {
    class Mask : public Jet, public AMask {
        protected:
            static /*constexpr*/ size_t max_health /*= 700*/;
            static /*constexpr*/ size_t max_speed/* = 2500*/;
            static /*constexpr*/ size_t max_guns_cnt/* = 10*/;
            static /*constexpr*/ size_t max_rocket_launchers_cnt/* = 10*/;

        public:
            double getDetectionRadius() const override;
    };
}
#endif