#include "model/Jet/include/jet.hpp"

namespace Model {

    // Как в описателе
    Jet::Jet(size_t health, size_t max_health, \
    size_t speed, size_t max_speed, \
    size_t max_guns, size_t max_rocketlaunchers, \
    size_t guns_cnt, size_t rocketlaunchers_cnt, \
    std::vector<std::shared_ptr<Weapon>> weapons, \
    Coordinates coords, \
    double detection_radius) {
        if (health > max_health || max_health == 0 || health == 0)
            throw std::invalid_argument("Invalid health.");
        if (speed > max_speed || max_speed < EPSYLON || speed < 0)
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
    }

    // Jet::Jet(size_t max_health, size_t max_speed, double detection_radius, size_t max_guns, size_t max_rockets) {
    //     if (!max_health || !max_speed)
    //         throw std::invalid_argument("Max health and max speed cannot be 0.");
    //     if (detection_radius < 0)
    //         throw std::invalid_argument("Detection radius cannot be less than 0.");
    //     _health = {max_health, max_health};
    //     _speed = {0, max_speed};
    //     _detection_radius = detection_radius;
    //     _guns_cnt = {0, max_guns};
    //     _rocketlaunchers_cnt = {0, max_rockets};
    // }

    // Jet::Jet(size_t max_health, size_t max_speed, \
    // double detection_radius, \
    // std::pair<size_t, size_t> guns_cnt, \
    // std::pair<size_t, size_t> rockets_cnt, \
    // std::vector<std::shared_ptr<Weapon>> weapons) {
    //     if (!max_health || !max_speed)
    //         throw std::invalid_argument("Max health and max speed cannot be 0.");
    //     if (detection_radius < 0)
    //         throw std::invalid_argument("Detection radius cannot be less than 0.");

    //     _health = {max_health, max_health};
    //     _speed = {0, max_speed};
    //     _detection_radius = detection_radius;
    //     _guns_cnt = guns_cnt;
    //     _rocketlaunchers_cnt = rockets_cnt;
    //     _weapons = std::move(weapons);
    // }

    // Jet::Jet(size_t max_health, \
    // size_t max_speed, \
    // double detection_radius, \
    // size_t guns_cnt, size_t max_guns_cnt, \
    // size_t rockets_cnt, size_t max_rockets_cnt, \
    // std::vector<std::shared_ptr<Weapon>> weapons) {
    //     if (!max_health || !max_speed)
    //         throw std::invalid_argument("Max health and max speed cannot be 0.");
    //     if (detection_radius < 0)
    //         throw std::invalid_argument("Detection radius cannot be less than 0.");

    //     _health = {max_health, max_health};
    //     _speed = {0, max_speed};
    //     _detection_radius = detection_radius;

    //     _guns_cnt = {guns_cnt, max_guns_cnt};
    //     _rocketlaunchers_cnt = {rockets_cnt, max_guns_cnt};
    //     _weapons = std::move(weapons);
    // }

    Jet::Jet(const Jet& other)
        : _health(other._health),
          _speed(other._speed),
          _guns_cnt(other._guns_cnt),
          _rocketlaunchers_cnt(other._rocketlaunchers_cnt),
          _detection_radius(other._detection_radius),
          _weapons(other._weapons),
          _debuff(other._debuff)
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
        return *this;
    }

    void Jet::move(double delta_x, double delta_y) {
        _coordinates.x += delta_x;
        _coordinates.y += delta_y;
    }

    void Jet::setDebuff(double new_debuff) {
        if (new_debuff < EPSYLON || new_debuff - 1 > EPSYLON)
            throw std::invalid_argument("Invalid debuff.");
        _debuff = new_debuff;
    }

    void Jet::takeDamage(size_t damage) {
        _health.first = std::max((size_t)0, _health.first - damage);
        // Что-то надо сделать, если самолет уничтожен
    }

    void Jet::takeDamage(std::shared_ptr<Weapon> damage_source) {           // Второй вариант реализации
        if (damage_source != nullptr)
            _health.first = std::max((size_t)0, _health.first - damage_source->getDamage());
    }


    //bool Jet::isReachable(std::shared_ptr<Jet> source)
    bool Jet::isReachable(Jet& source) {
        return ( _coordinates.distance(source._coordinates) <= source._detection_radius * maskRate() / source.enemyMaskDecrease() );
    }

    bool Jet::shoot(Jet &target) {
        if (!target.isReachable(*this))
            return false;
        
        WeaponType weapon_type = Weapon::randomWeaponType();
        for (const auto &weapon : _weapons) {
            if (weapon->getType() == weapon_type) {
                if (_coordinates.distance(target._coordinates) <= weapon->getDistance()) {
                    if ( weapon->getType() == WeaponType::RocketLauncher && !(weapon->isEmpty()) ) {
                        weapon->shoot(target);
                        bool missed = target.usePRO() && Weapon::isHit(target.proProbability() * enemyPRODercease());
                        if (!missed)
                            target.takeDamage(weapon->getDamage());
                    } 
                    else if (weapon->getType() == WeaponType::Gun)
                        weapon->shoot(target);
                }
            }
        }
        return true;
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
            res = std::min(res, weapon->getDistance());
        return res;
    }
}