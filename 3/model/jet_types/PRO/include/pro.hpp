#ifndef PRO_HPP
#define PRO_HPP
#include "model/Jet/include/jet.hpp"
#include <unordered_map>
#include <string>
namespace Model {

    class APRO {
        protected:
            std::pair<size_t, size_t> _charges; // current, max
            double _pro_probability;
        public:
            APRO() : _charges({5, 5}), _pro_probability(0.8) {}
            APRO(size_t charges, size_t max_charges, double probability) {
                if (charges > max_charges)
                    throw std::invalid_argument("Invalid charges.");
                if (probability < 0)
                    throw std::invalid_argument("Invalid PRO probability.");
                _charges = {charges, max_charges};
                _pro_probability = probability;
            }

            //virtual bool usePro() = 0;
    };

    class PRO : public Jet, public APRO {
        protected:
        public:
            PRO() : Jet(), APRO() {}
            PRO(size_t health, size_t max_health, 
            size_t speed, size_t max_speed, 
            size_t max_guns, size_t max_rocketlaunchers, 
            size_t guns_cnt, size_t rocketlaunchers_cnt, 
            std::vector<std::shared_ptr<Weapon>> &weapons, 
            Coordinates coords,
            double detection_radius, 
            size_t charges, size_t max_charges, 
            double probability) : 
            Jet(health, max_health, 
            speed, max_speed, 
            max_guns, max_rocketlaunchers, 
            guns_cnt, rocketlaunchers_cnt, 
            weapons, 
            coords, 
            detection_radius), 
            APRO(charges, max_charges, probability) {}
            
            bool usePRO() override;
            double proProbability() override { return _pro_probability * _debuff; }
            double maskRate() override { return 1; }
            double enemyMaskDecrease() override { return 1; } 
            double gunMissProbability() override { return 1; }
            double enemyPRODercease() override { return 1; }
            JetType getType() const override { return JetType::PRO; };
            //void /*bool*/ takeDamage(size_t damage, WeaponType w_type) override;
            [[nodiscard]] double getProbability() const {return _pro_probability; }
            void setProProbability(const double new_prob);
            [[nodiscard]] size_t getMaxCharges() const {return _charges.second; }
            [[nodiscard]] size_t getCurrentCharges() const {return _charges.first; }
            //double realProbability(std::unordered_map<std::string, Unit> enemy_units) const;
    };
}
#endif