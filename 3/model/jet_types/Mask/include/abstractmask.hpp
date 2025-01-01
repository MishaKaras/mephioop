#ifndef ABSTRACTMASK_HPP
#define ABSTRACTMASK_HPP
namespace Model {
    class AMask {
        protected:
            double _gun_miss_probability_rate;
            double _mask_rate;
        public:
            AMask() : _gun_miss_probability_rate(0.7), _mask_rate(0.7) {}
            AMask(double gun_rate, double detection_rate) {
                if (gun_rate < 0 || detection_rate < 0)
                    throw std::invalid_argument("Invalid rates.");
                _gun_miss_probability_rate = gun_rate;
                _mask_rate = detection_rate;
            }
    };
}
#endif