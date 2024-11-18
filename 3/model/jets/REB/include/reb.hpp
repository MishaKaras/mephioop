#ifndef REB_HPP
#define REB_HPP
#include "jet.hpp"
namespace Model {
    class Mask : public Jet {
        protected:
            static constexpr size_t max_health = 700;
            static constexpr size_t max_speed = 2500;
            static constexpr size_t max_guns_cnt = 10;
            static constexpr size_t max_rocket_launchers_cnt = 10;
            double detection_supress_rate;
            double mask__supress_rate;
            double pro_supress_rate;
        public:
            
    };
}
#endif