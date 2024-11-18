#ifndef PRO_HPP
#define PRO_HPP
#include "jet.hpp"
namespace Model {
    class Mask : public Jet {
        protected:
            static constexpr size_t max_health = 700;
            static constexpr size_t max_speed = 2500;
            static constexpr size_t max_guns_cnt = 10;
            static constexpr size_t max_rocket_launchers_cnt = 10;
            size_t current_charges;
            size_t max_charges;
            double pro_probability;
        public:
            void usePro();
            void takeDamage(size_t damage) override;
    };
}
#endif