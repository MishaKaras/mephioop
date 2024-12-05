#ifndef REB_HPP
#define REB_HPP
#include "model/Jet/include/jet.hpp"
namespace Model {

    class AREB {
        protected:
            double _detection_supress_rate;
            double _mask_supress_rate;
            double _pro_supress_rate;
    };

    class REB : public Jet, public AREB {
        protected:
        public:
            JetType getType() const override { return JetType::REB; };
            bool usePRO() override { return false; }
            double enemyMask() override { return 1; }
            double enemyMaskDecrease() override { return _mask_supress_rate; } 
            double gunMissProbability() override { return 1; }
            double proProbability() override { return 0; }
            double enemyPRODercease() override { return _pro_supress_rate; }
            [[nodiscard]] double getDetectionSupressRate() const {return _detection_supress_rate; };
            [[nodiscard]] double getMaskSupressRate() const {return _mask_supress_rate; };
            [[nodiscard]] double getPROSupressRate() const {return _pro_supress_rate; };
    };
}
#endif