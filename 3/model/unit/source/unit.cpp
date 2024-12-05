#include "model/unit/include/unit.hpp"

namespace Model {
    void Unit::addJet(std::shared_ptr<Jet> new_jet) {
        if (new_jet == nullptr)
            throw std::invalid_argument("Invalid jet pointer.");
        if (_jets_list.size() == 4)
            throw std::runtime_error("Unit is full.");
        _jets_list.push_back(new_jet);
    }

    void Unit::deleteJet(std::shared_ptr<Jet> delete_jet) {
        if (delete_jet == nullptr)
            throw std::invalid_argument("Invalid jet pointer.");

        for (auto it = _jets_list.begin(); it != _jets_list.end(); ++it) {
            if (*it == delete_jet) {
                _jets_list.erase(it);
                return ;
            }
        }
        throw std::runtime_error("Jet has not been found.");
    }

    double Unit::getDetectionRadius() const {
        double res = 0;
        for (const auto &jet : _jets_list) {
            res = std::max(res, jet->getDetectionRadius());
        }
        return res;
    }

    double Unit::getMaskRate() const {
        double res = 1.0;
        for (const auto &jet : _jets_list) {
            res = std::min(res, jet->enemyMask());
        }
        return res;
    }

    void Unit::stay() {
        std::cout << "Keeping position." << std::endl;
    }

    void Unit::move(Coordinates &destination) {
        if (destination.x == _coordinates.x && destination.y == _coordinates.y) {
            stay();
            return ;
        }
        double delta_x = destination.x - _coordinates.x;
        double delta_y = destination.y - _coordinates.y;
        _coordinates = std::move(destination);
        for (const auto &jet : _jets_list) {
            jet->move(delta_x, delta_y);
        }
    }

    void Unit::attack_jet(std::shared_ptr<Unit> enemy_unit, std::shared_ptr<Jet> enemy_jet) {
        
    }
}