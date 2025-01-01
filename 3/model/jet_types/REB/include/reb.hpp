#ifndef REB_HPP
#define REB_HPP
#include <jet.hpp>
namespace Model {

    class AREB {
        protected:
            double _reb_rate;
        public:
            AREB() : _reb_rate(0.7) {}

            explicit AREB(double rate) {
                if (rate < 0 || rate - 1 > EPSYLON)
                    throw std::invalid_argument("Invalid REB rate.");
                _reb_rate = rate;
            }
    };

    class REB : public Jet, public AREB {
        protected:
        public:
            REB() : Jet(), AREB() { _type = JetType::REB; }

            REB(size_t health, size_t max_health, \
                 size_t speed, size_t max_speed, \
                 size_t max_guns, size_t max_rocketlaunchers, \
                 size_t guns_cnt, size_t rocketlaunchers_cnt, \
                 std::vector<std::shared_ptr<Weapon>> &weapons, \
                 Coordinates coords, \
                 double detection_radius, \
                 double reb_rate
            ) : 
            Jet(health, max_health, \
            speed, max_speed, \
            max_guns, max_rocketlaunchers, \
            guns_cnt, rocketlaunchers_cnt, \
            weapons, \
            coords, \
            detection_radius,
            JetType::REB), AREB(reb_rate) {}

            // JetType getType() const override { return JetType::REB; };
            bool usePRO() override { return false; }
            double maskRate() override { return 1; }
            double enemyMaskDecrease() override { return _reb_rate; } 
            double gunMissProbability() override { return 1; }
            double proProbability() override { return 0; }
            double enemyPRODercease() override { return _reb_rate; }
            double enemyRadioDecrease() override { return _reb_rate; }
            
            [[nodiscard]] double getRebRate() const {return _reb_rate; };

            void setRebRate(double new_rate) {
                if (new_rate < EPSYLON || new_rate > 1)
                    throw std::invalid_argument("Invalid REB_rate.");
                _reb_rate = new_rate;
            }
    };
}
#endif