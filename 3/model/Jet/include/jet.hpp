/**
 * @file jet.hpp
 * @brief Definition of the Jet class for modeling combat aircraft.
 */
#ifndef JET_HPP
#define JET_HPP
#include <iostream>
#include <vector>
#include <memory>
#include <utility>
#include <limits>
#include "enums.hpp"
#include "weapon.hpp"
namespace Model {
    /**
     * @class Jet
     * @brief Base (expandable) class for modeling combat aircraft.
     *
     * This class describes the main characteristics and behavior of combat aircraft.
     * It is an abstract class that contains pure virtual methods which must
     * be implemented by derived classes.
     */
    class Jet {
        protected:
            std::pair<size_t, size_t> _health; ///< Current and maximum health.
            std::pair<double, double> _speed; ///< Current and maximum speed.
            std::pair<size_t, size_t> _guns_cnt; ///< Installed and maximum allowed number of guns.
            std::pair<size_t, size_t> _rocketlaunchers_cnt; ///< Installed and maximum allowed number of rocket launchers.
            double _detection_radius; ///< Detection radius.
            std::vector<std::shared_ptr<Weapon>> _weapons; ///< Vector of weapons installed on the aircraft.
            Coordinates _coordinates; ///< Current coordinates of the aircraft.
            double _debuff; ///< Debuff coefficient from REB enemy reducing specialities.
            JetType _type; ///< Type of aircraft.
        public:
            /// @brief Default constructor.
            Jet() : _health({10000, 10000}), _speed({0, 100}), _guns_cnt({0, 4}), _rocketlaunchers_cnt({0, 2}), _detection_radius(1000), _coordinates(Coordinates(0, 0)), _debuff(1), _type(JetType::Empty) {}
            
            /// @brief Parameterized constructor.
            /// @param health Current health.
            /// @param max_health Maximum health.
            /// @param speed Current speed.
            /// @param max_speed Maximum speed.
            /// @param max_guns Maximum allowed number of guns.
            /// @param max_rocketlaunchers Maximum allowed number of rocket launchers.
            /// @param guns_cnt Current number of guns.
            /// @param rocketlaunchers_cnt Current number of rocket launchers.
            /// @param weapons Vector of weapons.
            /// @param coords Aircraft coordinates.
            /// @param detection_radius Detection radius.
            /// @param type Type of aircraft.
            Jet(size_t health, size_t max_health, \
            size_t speed, size_t max_speed, \
            size_t max_guns, size_t max_rocketlaunchers, \
            size_t guns_cnt, size_t rocketlaunchers_cnt, \
            std::vector<std::shared_ptr<Weapon>> weapons, \
            Coordinates coords, \
            double detection_radius, 
            JetType type);

            /// @brief Copy constructor.
            /// @param other Another Jet object to copy.
            Jet(Jet &other);

            /**
             * @brief Assignment operator.
             * @param other Another Jet object to assign.
             * @return Reference to the current object.
             */
            Jet &operator=(const Jet &other);

            void update() {}

            /**
             * @brief Gets the type of the aircraft.
             * @return The type of the aircraft.
             */
            JetType getType() { return _type; }

            /**
             * @brief Applies damage to the aircraft.
             * @param damage Amount of damage.
             */
            void takeDamage(size_t damage);

            /**
             * @brief Checks if the aircraft is destroyed.
             * @return true if the current health == 0; false otherwise.
             */
            bool isDestroyed() const { return _health.first <= 0; }
            
            /**
             * @brief Executes an attack on a target.
             * @param target Pointer to the target.
             */
            void shoot(std::shared_ptr<Jet> target);

            /**
             * @brief Adds a weapon to the aircraft.
             * @param weapon Pointer to the weapon.
             * @throws std::invalid_argument If the weapon pointer is invalid.
             */
            void addWeapon(std::shared_ptr<Weapon> weapon);

            /**
             * @brief Gets the maximum of all weapons attack radius.
             * @return The attack radius.
             */
            size_t attackRadius() const;
            ~Jet() = default;

            /**
             * @brief Moves the aircraft.
             * @param delta_x Change in X-coordinate.
             * @param delta_y Change in Y-coordinate.
             */
            void move(double delta_x, double delta_y);



            /// @brief Pure virtual method for Mask jet
            /// @return mask coefficient
            virtual double maskRate() = 0;     // Показатель маскировки    (Для Mask)
            
            /// @brief Pure virtual method for Mask jet
            /// @return the coefficient of change percentage of hits
            virtual double gunMissProbability() = 0;         // Коэффициент увеличения вероятности промаха из пушки    (для Mask)
            
            /// @brief Pure virtual method for REB and Radio detection jet
            /// @return the coefficient of ignoring masking
            virtual double enemyMaskDecrease() = 0;          // Показатель игнорирования маскировки   (для радиообнаружения и РЭБ)
            
            /// @brief Pure virtual method for REB jet
            /// @return the coefficient of enemy PRO system debuff
            virtual double enemyPRODercease() = 0;           // Уменьшение вероятности срабатывания ПРО    (для РЭБ)
            
            /// @brief Pure virtual method for REB jet
            /// @return the coefficient of enemy radio-detection system debuff
            virtual double enemyRadioDecrease() = 0;           // Уменьшение показателя радиообнаружения    (для РЭБ)
            
            /// @brief Pure virtual method for PRO jet
            /// @return the coefficient of PRO system probability
            virtual double proProbability() = 0;             // Вероятность срабатывания ПРО    (для ПРО)
            
            /// @brief Pure virtual method for PRO jet
            /// @return PRO system usage method
            virtual bool usePRO() = 0;                      // Проверка возможности использования ПРО (для ПРО)



            /**
             * @brief Sets the detection radius.
             * @param new_radius New detection radius.
             * @throws std::invalid_argument If the radius value is invalid.
             */            
            void setDetectionRadius(double new_radius);
            
            //bool isReachable(std::shared_ptr<Jet> source);

            /**
             * @brief Checks if a jet is reachable for shooting.
             * @param source Source checking the reachability.
             * @return true if the jet is reachable; false otherwise.
             */
            bool isReachable(Jet& source);

            /// @brief Getter for debuff sufferd from enemy REB jet
            /// @return Debuff coefficient
            [[nodiscard]] double getDebuff() {return _debuff; }

            /**
             * @brief Sets the debuff coefficient.
             * @param new_debuff New debuff coefficient.
             * @throws std::invalid_argument If the debuff value is invalid.
             */
            void setDebuff(double new_debuff);
            
            /// @brief Sets the coordinates.
            /// @param new_ccordinates New coordinates.
            void setCoordinates(Coordinates &new_ccordinates) { _coordinates = std::move(new_ccordinates); }
            
            /// @brief Sets the coordinates separately.
            /// @param new_x New X-coordinate.
            /// @param new_y New Y-coordinate.
            void setCoordinates(double new_x, double new_y);

            /**
             * @brief Sets the health.
             * @param new_health New health value.
             * @throws std::invalid_argument If the health value is invalid.
             */
            void setHealth(double new_health);

            /**
             * @brief Sets the speed.
             * @param new_speed New speed value.
             * @throws std::invalid_argument If the speed value is invalid.
             */        
            void setSpeed(double new_speed);

            /// @brief Gets the detection radius.
            /// @return Detection radius.
            [[nodiscard]] double getDetectionRadius() const {return _detection_radius; }
            
            /// @brief Gets the list of weapons
            /// @return std::list of pointers on weapons
            std::vector<std::shared_ptr<Weapon>> getWeaponList() const {return _weapons;};
            
            /// @brief Gets current health
            /// @return Current health (health.first)
            [[nodiscard]] size_t getHealth() const {return _health.first; };
            
            /// @brief Gets maximum health
            /// @return Maximum health (health.second)
            [[nodiscard]] size_t getMaxHealth() const {return _health.second; };
            
            /// @brief Gets current speed
            /// @return Current speed (speed.first)
            [[nodiscard]] double getSpeed() const {return _speed.first; };
            
            /// @brief Gets maximum speed
            /// @return Maximum speed (speed.second)
            [[nodiscard]] double getMaxSpeed() const {return _speed.second; };
            
            /// @brief Gets current amount of guns
            /// @return Current amount of guns (guns.first)
            [[nodiscard]] size_t getGunsAmount() const {return _guns_cnt.first; };
            
            /// @brief Gets maximum amount of guns
            /// @return Maximum amount of guns (guns.second)
            [[nodiscard]] size_t getMaxGunsAmount() const {return _guns_cnt.second; };
            
            /// @brief Gets current amount of rocket launchers
            /// @return Current amount of rocket launchers (launchers.first)
            [[nodiscard]] size_t getRocketLaunchersAmount() const {return _rocketlaunchers_cnt.first; };
            
            /// @brief Gets maximum amount of rocket launchers
            /// @return Maximum amount of rocket launchers (launchers.second)
            [[nodiscard]] size_t getMaxRocketLaunchersAmount() const {return _rocketlaunchers_cnt.second; };
            
            /// @brief Gets current coordinates of jet
            /// @return Current coordinates
            [[nodiscard]] const Coordinates& getCoordinates() const { return _coordinates; }
    };
    
}
#endif