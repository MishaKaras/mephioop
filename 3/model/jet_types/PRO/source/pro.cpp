#include "model/jet_types/PRO/include/pro.hpp"

namespace Model {

    void PRO::setProProbability(const double new_prob) {
        if (new_prob < 0 || (new_prob - 1) > 0)
            throw std::invalid_argument("Invalid probability.");
        _pro_probability = new_prob;
    }

    bool PRO::usePRO() {
        if (_charges.first <= 0)
            return false;
        --_charges.first;
        return true;
    }
}