#ifndef ABSTRACTMASK_HPP
#define ABSTRACTMASK_HPP
namespace Model {
    class AMask {
        protected:
            double _gun_miss_probability_rate;
            double _detection_decrease_rate;
        public:
            AMask() : _gun_miss_probability_rate(0), _detection_decrease_rate(1) {}
            AMask(double gun_rate, double detection_rate) {
                if (gun_rate < 0 || detection_rate < 0)
                    throw std::invalid_argument("Invalid rates.");
                _gun_miss_probability_rate = gun_rate;
                _detection_decrease_rate = detection_rate;
            }
    };
}
#endif