#ifndef JET_HPP
#define JET_HPP
#include <iostream>
#include <vector>
#include <memory>
#include <utility>
#include "../../enums/include/enums.hpp"
#include "../../weapons/Weapon/include/weapon.hpp"
namespace Model {
    class Jet {
        protected:
            std::pair<size_t, size_t> _health; // <current, max>
            std::pair<double, double> _speed;
            std::pair<size_t, size_t> _guns_cnt;
            std::pair<size_t, size_t> _rocketlaunchers_cnt;
            double _detection_radius;
            std::vector<std::shared_ptr<Weapon>> _weapons;
            Coordinates _coordinates;
            double _debuff;
            JetType _type;
        public:
            Jet() : _health({100, 100}), _speed({0, 100}), _guns_cnt({0, 4}), _rocketlaunchers_cnt({0, 2}), _detection_radius(1000), _coordinates(Coordinates(0, 0)), _debuff(1), _type(JetType::Empty) {}
            
            
            Jet(size_t health, size_t max_health, \
            size_t speed, size_t max_speed, \
            size_t max_guns, size_t max_rocketlaunchers, \
            size_t guns_cnt, size_t rocketlaunchers_cnt, \
            std::vector<std::shared_ptr<Weapon>> weapons, \
            Coordinates coords, \
            double detection_radius, 
            JetType type);       // Как в описателе

            Jet(Jet &other);
            Jet &operator=(const Jet &other);
            void update() {}
            JetType getType() { return _type; }

            void takeDamage(size_t damage);
            bool isDestroyed() const { return _health.first <= 0; }
            
            void shoot(std::shared_ptr<Jet> target);
            void addWeapon(std::shared_ptr<Weapon> weapon);
            size_t attackRadius() const;
            ~Jet() = default;

            void move(double delta_x, double delta_y);

            virtual double maskRate() = 0;     // Показатель маскировки    (Для Mask)
            virtual double gunMissProbability() = 0;         // Коэффициент увеличения вероятности промаха из пушки    (для Mask)
            
            virtual double enemyMaskDecrease() = 0;          // Показатель игнорирования маскировки   (для радиообнаружения и РЭБ)
            virtual double enemyPRODercease() = 0;           // Уменьшение вероятности срабатывания ПРО    (для РЭБ)
            virtual double enemyRadioDercease() = 0;           // Уменьшение показателя радиообнаружения    (для РЭБ)
            
            virtual double proProbability() = 0;             // Вероятность срабатывания ПРО    (для ПРО)
            virtual bool usePRO() = 0;                      // Проверка возможности использования ПРО (для ПРО)

            

            
            bool isReachable(std::shared_ptr<Jet> source);
            bool isReachable(Jet& source);

            [[nodiscard]] double getDebuff() {return _debuff; }
            void setDebuff(double new_debuff);
            
            void setCoordinates(Coordinates &new_ccordinates) { _coordinates = std::move(new_ccordinates); }
            void setCoordinates(double new_x, double new_y);

            void setHealth(double new_health);
            void setSpeed(double new_speed);


            [[nodiscard]] double getDetectionRadius() const {return _detection_radius; }
            std::vector<std::shared_ptr<Weapon>> getWeaponList() const {return _weapons;};
            [[nodiscard]] size_t getHealth() const {return _health.first; };
            [[nodiscard]] size_t getMaxHealth() const {return _health.second; };
            [[nodiscard]] double getSpeed() const {return _speed.first; };
            [[nodiscard]] double getMaxSpeed() const {return _speed.second; };
            [[nodiscard]] size_t getGunsAmount() const {return _guns_cnt.first; };
            [[nodiscard]] size_t getMaxGunsAmount() const {return _guns_cnt.second; };
            [[nodiscard]] size_t getRocketLaunchersAmount() const {return _rocketlaunchers_cnt.first; };
            [[nodiscard]] size_t getMaxRocketLaunchersAmount() const {return _rocketlaunchers_cnt.second; };
            [[nodiscard]] const Coordinates& getCoordinates() const { return _coordinates; }
    };
    
}
#endif