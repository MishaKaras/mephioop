#include <jet.hpp>

namespace Model {

    // Как в описателе
    Jet::Jet(size_t health, size_t max_health, \
    size_t speed, size_t max_speed, \
    size_t max_guns, size_t max_rocketlaunchers, \
    size_t guns_cnt, size_t rocketlaunchers_cnt, \
    std::vector<std::shared_ptr<Weapon>> weapons, \
    Coordinates coords, \
    double detection_radius,
    JetType type) {
        if (health > max_health || max_health == 0 || health == 0)
            throw std::invalid_argument("Invalid health.");
        if (speed > max_speed || max_speed < EPSYLON)
            throw std::invalid_argument("Invalid speed.");
        if (guns_cnt > max_guns || rocketlaunchers_cnt > max_rocketlaunchers)
            throw std::invalid_argument("Invalid weapons cnt.");
        if (detection_radius < 0)
            throw std::invalid_argument("Invalid detection radius.");
        
        _speed = {speed, max_speed};
        _health = {health, max_health};
        _guns_cnt = {guns_cnt, max_guns};
        _rocketlaunchers_cnt = {rocketlaunchers_cnt, max_rocketlaunchers};
        _detection_radius = detection_radius;
        _coordinates = std::move(coords);
        if (!weapons.empty())
            _weapons = std::move(weapons);
        _debuff = 1;
        _type = type;
    }

    Jet::Jet(Jet& other)
        : _health(other._health),
          _speed(other._speed),
          _guns_cnt(other._guns_cnt),
          _rocketlaunchers_cnt(other._rocketlaunchers_cnt),
          _detection_radius(other._detection_radius),
          _weapons(other._weapons),
          _debuff(other._debuff),
          _type(other._type)
    { }

    Jet & Jet::operator=(const Jet& other) {
        if (this == &other)
            return *this;
        
        _health = other._health;
        _speed = other._speed;
        _guns_cnt = other._guns_cnt;
        _rocketlaunchers_cnt = other._rocketlaunchers_cnt;
        _detection_radius = other._detection_radius;
        _weapons = other._weapons;
        _debuff = other._debuff;
        _type = other._type;
        return *this;
    }

    void Jet::move(double delta_x, double delta_y) {
        _coordinates.x += delta_x;
        _coordinates.y += delta_y;
    }

    void Jet::setCoordinates(double new_x, double new_y) {
        _coordinates.x = new_x;
        _coordinates.y = new_y;
    }

    void Jet::setHealth(double new_health) {
        if (new_health > _health.second || new_health < 0)
            throw std::invalid_argument("Incorrect health.");
        _health.first = new_health;
    }

    void Jet::setSpeed(double new_speed) {
        if (new_speed > _speed.second || new_speed < 0)
            throw std::invalid_argument("Incorrect speed.");
        _speed.first = new_speed;
    }

    void Jet::setDebuff(double new_debuff) {
        if (new_debuff < EPSYLON || new_debuff - 1 > EPSYLON)
            throw std::invalid_argument("Invalid debuff.");
        _debuff = new_debuff;
    }

    void Jet::setDetectionRadius(double new_radius) {
        if (new_radius < EPSYLON)
            throw std::invalid_argument("Invalid new radius.");
        _detection_radius = new_radius;
    }

    void Jet::takeDamage(size_t damage) {
        if (damage > _health.first)
            _health.first = 0;
        else
            _health.first -= damage;
    }


    //bool Jet::isReachable(std::shared_ptr<Jet> source) {
    bool Jet::isReachable(Jet& source) {
        return ( _coordinates.distance(source._coordinates) <= source._detection_radius * maskRate() / source.enemyMaskDecrease() * enemyRadioDecrease());
    
    }

    void Jet::shoot(std::shared_ptr<Jet> target) {
        if (target->isDestroyed())
            return ;
        if (!target->isReachable(*this)) {
            //std::cout << "\nСАМОЛЕТ НЕДОСТИЖИМ!!!\n";
            return ;
        }
        WeaponType weapon_type = Weapon::randomWeaponType();
        for (const auto &weapon : _weapons) {
            if (weapon->getType() == weapon_type) {
                if (_coordinates.distance(target->_coordinates) <= weapon->getDistance()) {
                    double miss_probability_rate = 1;
                    switch (weapon_type)
                    {
                    case WeaponType::Gun:
                        //std::cout << "\nСТРЕЛЬБА ИЗ ПУШКИ\n";
                        miss_probability_rate = target->gunMissProbability();
                        break;
                    
                    case WeaponType::RocketLauncher:
                        //std::cout << "\nСТРЕЛЬБА ИЗ РАКЕТНИЦЫ\n";
                        if (!weapon->isEmpty()) {
                            if (target->usePRO()) {
                                miss_probability_rate = target->proProbability() * enemyPRODercease();
                            }
                            else
                                miss_probability_rate = 0;
                        }
                        break;
                    }
                    for (size_t i = 0; i < weapon->getFireSpeed(); ++i) {
                        bool on_target = weapon->shoot(miss_probability_rate);
                        if (on_target) {
                            target->takeDamage(weapon->getDamage());
                        }
                    }
                }
            }
        }
    }

    void Jet::addWeapon(std::shared_ptr<Weapon> weapon) {
        if (weapon == nullptr)
            throw std::invalid_argument("Invalid weapon.");

        switch (weapon->getType())
        {
        case WeaponType::Gun:
            if (_guns_cnt.first < _guns_cnt.second) 
                _guns_cnt.first++;
            else
                throw std::runtime_error("Maximum guns.");
            break;
        case WeaponType::RocketLauncher:
            if (_rocketlaunchers_cnt.first < _rocketlaunchers_cnt.second) 
                _rocketlaunchers_cnt.first++;
            else
                throw std::runtime_error("Maximum rocket launchers.");
            break;
        }
        _weapons.push_back(weapon);
    }

    size_t Jet::attackRadius() const {
        size_t res = 0;
        for (const auto &weapon : _weapons)
            res = std::max(res, weapon->getDistance());
        return res;
    }
}