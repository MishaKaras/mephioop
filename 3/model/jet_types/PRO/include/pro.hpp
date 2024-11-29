#ifndef PRO_HPP
#define PRO_HPP
#include "model/Jet/include/jet.hpp"
namespace Model {

    class APRO {
        protected:
            // size_t current_charges;
            // size_t max_charges;
            std::pair<size_t, size_t> _charges; // current, max
            double _pro_probability;
        public:
            virtual void usePro() = 0;
    };

    class PRO : public Jet, public APRO {
        protected:
        public:
            void usePro() override;
            JetType getType() const override { return JetType::PRO; };
            void takeDamage(size_t damage) override;
            [[nodiscard]] double getProbability() const {return _pro_probability; }
            [[nodiscard]] size_t getMaxCharges() const {return _charges.second; }
            [[nodiscard]] size_t getCurrentCharges() const {return _charges.first; }

    };
}
#endif