#ifndef JET_HPP
#define JET_HPP
#include <iostream>
#include <vector>
#include <memory>
#include <utility>
#include "enums.hpp"
#include "weapon.hpp"
namespace Model {
    class Jet {
        protected:
            std::pair<size_t, size_t> _health; // <current, max>
            std::pair<size_t, size_t> _speed;
            std::pair<size_t, size_t> _guns_cnt;
            std::pair<size_t, size_t> _rocketlaunchers_cnt;
            double _detection_radius;
            std::vector<std::shared_ptr<Weapon>> _weapons;
            Coordinates _coordinates;
        public:
            Jet() : _health({100, 100}), _speed({0, 100}), _guns_cnt({0, 4}), _rocketlaunchers_cnt({0, 2}), _detection_radius(1000), _coordinates(Coordinates(0, 0)) {}
            // Jet(size_t max_health, size_t max_speed, double detection_radius, size_t max_guns, size_t max_rockets);
            
            // Jet(size_t max_health, size_t max_speed, double detection_radius, std::pair<size_t, size_t> guns_cnt, std::pair<size_t, size_t> rockets_cnt, std::vector<std::shared_ptr<Weapon>> weapons);
            
            // Jet(size_t max_health, \
            //     size_t max_speed, \
            //     double detect_radius, \
            //     size_t guns_cnt, size_t max_guns_cnt, \
            //     size_t rockets_cnt, size_t max_rockets_cnt, \
            //     std::vector<std::shared_ptr<Weapon>> weapons);      // Конструктор с заданием всеми параметрами в виде отдельных переменных типа size_t
            
            Jet(size_t health, size_t max_health, \
            size_t speed, size_t max_speed, \
            size_t max_guns, size_t max_rocketlaunchers, \
            size_t guns_cnt, size_t rocketlaunchers_cnt, \
            std::vector<std::shared_ptr<Weapon>> weapons, \
            Coordinates coords, \
            double detection_radius);       // Как в описателе

            Jet(const Jet &other);
            Jet &operator=(const Jet &other);

            [[nodiscard]] virtual JetType getType() const = 0;

            void takeDamage(size_t damage/*, WeaponType w_type*/);
            void takeDamage(std::shared_ptr<Weapon> damage_source);
            bool isDestroyed() const { return _health.first <= 0; }
            
            virtual bool shoot(WeaponType weapon, Jet &target);
            virtual void addWeapon(std::shared_ptr<Weapon> weapon);
            size_t attackRadius() const;
            virtual ~Jet() = default;

            void move(double delta_x, double delta_y);
            
            [[nodiscard]] virtual double maskRate() = 0;     // Показатель маскировки    (Для Mask)
            [[nodiscard]] virtual double gunMissProbability() = 0;         // Коэффициент увеличения вероятности промаха из пушки    (для Mask)
            
            [[nodiscard]] virtual double enemyMaskDecrease() = 0;          // Показатель игнорирования маскировки   (для радиообнаружения и РЭБ)
            [[nodiscard]] virtual double enemyPRODercease() = 0;           // Уменьшение вероятности срабатывания ПРО    (для РЭБ)
            [[nodiscard]] virtual double enemyRadioDercease() = 0;           // Уменьшение показателя радиообнаружения    (для РЭБ)
            
            [[nodiscard]] virtual double proProbability() = 0;             // Вероятность срабатывания ПРО    (для ПРО)
            [[nodiscard]] virtual bool usePRO() = 0;                       // Проверка возможности использования ПРО (для ПРО)

            
            //virtual bool isReachable(std::shared_ptr<Jet> source);
            virtual bool isReachable(Jet& source);

            [[nodiscard]] virtual double getDetectionRadius() const {return _detection_radius; };
            std::vector<std::shared_ptr<Weapon>> getWeaponList() const {return _weapons;};
            [[nodiscard]] size_t getHealth() const {return _health.first; };
            [[nodiscard]] size_t getMaxHealth() const {return _health.second; };
            [[nodiscard]] size_t getSpeed() const {return _speed.first; };
            [[nodiscard]] size_t getMaxSpeed() const {return _speed.second; };
            [[nodiscard]] size_t getGunsAmount() const {return _guns_cnt.first; };
            [[nodiscard]] size_t getMaxGunsAmount() const {return _guns_cnt.second; };
            [[nodiscard]] size_t getRocketLaunchersAmount() const {return _rocketlaunchers_cnt.first; };
            [[nodiscard]] size_t getMaxRocketLaunchersAmount() const {return _rocketlaunchers_cnt.second; };
            [[nodiscard]] const Coordinates& getCoordinates() const { return _coordinates; }
    };
    
}
#endif