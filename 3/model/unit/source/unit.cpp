#include <unit.hpp>

namespace Model {
    
    void Unit::update(double delta_time) {
        if (_jets_list.empty() || isDestroyed())
            return ;
        if (_enemy_target != nullptr)
        {
            if (!_enemy_target->isDestroyed())
                attack_unit(_enemy_target);
            else
                _enemy_target = nullptr;
        }

        double unit_speed = getSpeed();
        //std::cout << "Unit speed: " << unit_speed << std::endl;

        double dx = _target_coordinates.x - _coordinates.x;
        double dy = _target_coordinates.y - _coordinates.y;
        double distance = _target_coordinates.distance(_coordinates);
        //std::cout << "dx: " << dx << "dy: " << dy << std::endl;

        double max_distance = unit_speed * delta_time;

        double move_ratio = std::min(1.0, max_distance / distance);
        double move_x = dx * move_ratio;
        double move_y = dy * move_ratio;
        //std::cout << "move_x: " << move_x << "move_y: " << move_y << std::endl;

        _coordinates.x += move_x;
        _coordinates.y += move_y;

        for (auto &jet : _jets_list)
            jet->move(move_x, move_y);
    }
    
    
    void Unit::addJet(std::shared_ptr<Jet> new_jet) {
        if (new_jet == nullptr)
            throw std::invalid_argument("Invalid jet pointer.");
        if (_jets_list.size() == _MAX_JETS)
            throw std::runtime_error("Unit is full.");
        
        double new_x = 0, new_y = 0;
        switch (_shape)
        {
        case Shape::Line:
            new_y = _coordinates.y;
            new_x = _coordinates.x + (static_cast<double>(_jets_list.size()) - 1.5) * _padding;
            break;
        case Shape::Column:
            new_x = _coordinates.x;
            new_y = _coordinates.y + (static_cast<double>(_jets_list.size()) - 1.5) * _padding;
            break;
        case Shape::Square:
            int row = (_jets_list.size() < 2) ? 1 : -1;
            int column = (_jets_list.size() % 2) ? 1 : -1;
            new_x = _coordinates.x + column * _padding;
            new_y = _coordinates.y + row * _padding;
            break;
        }
        new_jet->setCoordinates(new_x, new_y);
        _jets_list.push_back(new_jet);
    }

    double Unit::getSpeed() {
        if (_jets_list.empty() || isDestroyed()) {
            return 0.0; // Возвращаем 0, если список пуст
        }

        auto minSpeedJet = std::min_element(_jets_list.begin(), _jets_list.end(),
        [](const auto& lhs, const auto& rhs) {
            return lhs->getSpeed() < rhs->getSpeed();
        });

        return (*minSpeedJet)->getSpeed();
    }

    void Unit::deleteJet(const std::shared_ptr<Jet> &delete_jet) {
        if (delete_jet == nullptr)
            throw std::invalid_argument("Invalid jet pointer.");

        auto it = std::find(_jets_list.begin(), _jets_list.end(), delete_jet);
        if (it != _jets_list.end())
            _jets_list.erase(it);
        else
            throw std::invalid_argument("Jet not found in unit.");
    }

    unsigned short Unit::getJetsCount() const {
        return _jets_list.size();
    }

    unsigned short Unit::getAliveJetsCount() const {
        return std::count_if(_jets_list.begin(), _jets_list.end(), [](const std::shared_ptr<Jet>& jet) { return !jet->isDestroyed(); } );
    }

    double Unit::getDetectionRadius() const {        
        if (_jets_list.empty() || isDestroyed()) {
            return 0.0; // Возвращаем 0, если список пуст
        }

        auto maxRadiusJet = std::max_element(_jets_list.begin(), _jets_list.end(),
        [](const auto& lhs, const auto& rhs) {
            return lhs->getDetectionRadius() < rhs->getDetectionRadius();
        });

        return (*maxRadiusJet)->getDetectionRadius();
    }

    double Unit::getMaskRate() const {
        double res = 1.0;
        for (const auto &jet : _jets_list) {
            res = std::min(res, jet->maskRate());
        }
        return res;
    }

    bool Unit::isDestroyed() const {
        return std::all_of(_jets_list.begin(), _jets_list.end(), [](const std::shared_ptr<Jet>& fighter) { return fighter->isDestroyed(); });
    }

    void Unit::stay() {
        _target_coordinates = _coordinates;
    }

    void Unit::move(Coordinates destination) {
        _target_coordinates = destination;
    }

    void Unit::attack_unit(std::shared_ptr<Unit> enemy_unit) {
        if (enemy_unit == nullptr)
            throw std::invalid_argument("Invalid enemy unit.");
        
        for (auto &jet : _jets_list) {
            if (jet->isDestroyed())
                continue;
            
            std::shared_ptr<Jet> closestTarget = nullptr;
            double minDist = std::numeric_limits<double>::max();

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
                //std::cout << "\nАТАКУЕМ!\n";
                jet->shoot(closestTarget);
            }
        }
        if (enemy_unit == _enemy_target && enemy_unit->isDestroyed())
            _enemy_target = nullptr;
    }
}