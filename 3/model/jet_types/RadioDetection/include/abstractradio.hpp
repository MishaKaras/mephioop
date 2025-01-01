#ifndef ABSTRACTRADIO_HPP
#define ABSTRACTRADIO_HPP
#include <iostream>
namespace Model {
    class ARadio {
        protected:
            double _mask_decrease_rate;
        public:
            ARadio() : _mask_decrease_rate(0.7) {}
            explicit ARadio(double mask_decrease_rate) {
                if (mask_decrease_rate < 0 || mask_decrease_rate > 1)
                    throw std::invalid_argument("Invalid rate.");
                _mask_decrease_rate = mask_decrease_rate;
            }
    };
}
#endif