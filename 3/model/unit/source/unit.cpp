#include "model/unit/include/unit.hpp"

namespace Model {
    
    void Unit::update(double delta_time) {
        double unit_speed = getSpeed();

        double dx = _target_coordinates.x - _coordinates.x;
        double dy = _target_coordinates.y - _coordinates.y;
        double distance = _target_coordinates.distance(_coordinates);

        double max_distance = unit_speed * delta_time;

        double move_ratio = std::min(1.0, max_distance / distance);
        double move_x = dx * move_ratio;
        double move_y = dy * move_ratio;

        _coordinates.x += move_x;
        _coordinates.y += move_y;

        for (auto &jet : _jets_list)
            jet->move(move_x, move_y);
    }
    
    
    void Unit::addJet(std::shared_ptr<Jet> new_jet) {
        if (new_jet == nullptr)
            throw std::invalid_argument("Invalid jet pointer.");
        if (_jets_list.size() == 4)
            throw std::runtime_error("Unit is full.");
        _jets_list.push_back(new_jet);
        
        if (new_jet->getType() == JetType::REB)
            updateSkills(new_jet);
    }

    // void Unit::updateSkills(std::shared_ptr<Jet> new_jet) {
    //     for (auto &jet : _jets_list) {
    //         if (jet == new_jet || jet->getCoordinates().distance(new_jet->getCoordinates()) > new_jet->getDetectionRadius())
    //             continue;

            
    //     }
    // }

    double Unit::getSpeed() {
        double res = std::numeric_limits<double>::max();
        for (const auto &jet : _jets_list) 
            res = std::min(res, jet->getSpeed());
        return res;
    }

    void Unit::deleteJet(const std::shared_ptr<Jet> &delete_jet) {
        if (delete_jet == nullptr)
            throw std::invalid_argument("Invalid jet pointer.");

        _jets_list.erase(std::remove(_jets_list.begin(), _jets_list.end(), delete_jet), _jets_list.end());

        // for (auto it = _jets_list.begin(); it != _jets_list.end(); ++it) {
        //     if (*it == delete_jet) {
        //         _jets_list.erase(it);
        //         return ;
        //     }
        // }
        // throw std::runtime_error("Jet has not been found.");
    }

    unsigned short Unit::getJetsCount() const {
        return _jets_list.size();
    }

    unsigned short Unit::getAliveJetsCount() const {
        return std::count_if(_jets_list.begin(), _jets_list.end(), [](const std::shared_ptr<Jet>& jet) { return !jet->isDestroyed(); } );
    }

    double Unit::getDetectionRadius() const {
        double res = 0;
        for (const auto &jet : _jets_list) {
            res = std::max(res, jet->getDetectionRadius());
        }
        return res;
        //return std::max(_jets_list.begin(), _jets_list.end(), [](const std::shared_ptr<Jet>& jet) { return jet->getDetectionRadius(); } );
    }

    double Unit::getMaskRate() const {
        double res = 1.0;
        for (const auto &jet : _jets_list) {
            res = std::min(res, jet->maskRate());
        }
        return res;
    }

    bool Unit::isDestroyed() {
        return std::all_of(_jets_list.begin(), _jets_list.end(), [](const std::shared_ptr<Jet>& fighter) { return fighter->isDestroyed(); });
    }

    void Unit::stay() {
        std::cout << "Keeping position." << std::endl;
    }

    void Unit::move(Coordinates &destination) {
        // if (destination.x == _coordinates.x && destination.y == _coordinates.y) {
        //     stay();
        //     return ;
        // }
        // double delta_x = destination.x - _coordinates.x;
        // double delta_y = destination.y - _coordinates.y;
        // _coordinates = std::move(destination);
        // for (const auto &jet : _jets_list) {
        //     jet->move(delta_x, delta_y);
        // }

        _target_coordinates.x = destination.x;
        _target_coordinates.y = destination.y;
        //_target_coordinates = std::move(destination);
    }

    void Unit::attack_jet(/*std::shared_ptr<Unit> enemy_unit, */std::shared_ptr<Jet> enemy_jet, WeaponType w_type) {
        if (enemy_jet == nullptr)
            throw std::invalid_argument("Invalid Jet pointer.");

        for (auto &jet : _jets_list) {
            if (!(jet->isDestroyed())) {
                jet->shoot(*enemy_jet);
            }
        }
    }

    void Unit::attack_unit(std::shared_ptr<Unit> enemy_unit) {
        if (enemy_unit == nullptr)
            throw std::invalid_argument("Invalid enemy unit.");
        
        for (auto &jet : _jets_list) {
            if (jet->isDestroyed())
                continue;
            
            std::shared_ptr<Jet> closestTarget = nullptr;
            int minDist = INT_MAX;

            for (auto& target : enemy_unit->getJetsList()) {
                if (!target->isDestroyed()) {
                    double dist = jet->getCoordinates().distance(target->getCoordinates());
                    if (dist <= minDist) {
                        closestTarget = target;
                        minDist = dist;
                    }
                }
            }

            if (closestTarget) {
                jet->shoot(*closestTarget);        // Что-то придумать с типом оружия для атаки
            }
        }
    }
}