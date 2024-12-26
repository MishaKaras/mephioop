#ifndef UNIT_HPP
#define UNIT_HPP
#include "../../enums/include/enums.hpp"
#include "../../Jet/include/jet.hpp"
#include <list>
#include <memory>
#include <algorithm>
#include <climits>
#include <limits>
namespace Model {
    class Unit {
        protected:
            static constexpr double _padding = 20.0;
            static constexpr size_t _MAX_JETS = 4;
            Coordinates _coordinates;
            std::list< std::shared_ptr<Jet> > _jets_list;
            Shape _shape;
            Coordinates _target_coordinates;
            std::shared_ptr<Unit> _enemy_target;
        public:
            Unit() : _coordinates(Coordinates(0, 0)),  _shape(Shape::Line), _target_coordinates(Coordinates(0, 0)), _enemy_target(nullptr) {}
            
            Unit(const Coordinates coordinates, 
                const Shape shape, 
                std::list<std::shared_ptr<Jet>> jets_list)
                : _coordinates(coordinates), 
                _shape(shape), 
                _target_coordinates(coordinates), // Целевые координаты изначально равны текущим
                _enemy_target(nullptr) // Сначала цели нет
            {
                if (jets_list.empty()) {
                    throw std::invalid_argument("Unit must have at least one jet.");
                }
                else {  // Добавление самолетов согласно форме
                    for (auto jetIt = jets_list.begin(); jetIt != jets_list.end(); ++jetIt)
                        addJet(*jetIt);
                }
            }


            void addJet(std::shared_ptr<Jet> new_jet);
            void deleteJet(const std::shared_ptr<Jet> &delete_jet);
            double getDetectionRadius() const;
            double getMaskRate() const;
            unsigned short getJetsCount() const;
            unsigned short getAliveJetsCount() const;
            bool isDestroyed() const;
            double getSpeed();
            void update(double delta_time); // Изменяет координаты каждого самолета
            // Orders
            void stay();
            void move(Coordinates destination);
            void attack_unit(std::shared_ptr<Unit> enemy_unit);        

            [[nodiscard]] Coordinates getCoordinates() const {return _coordinates; }
            [[nodiscard]] Coordinates getTargetCoordinates() const {return _target_coordinates; }
            [[nodiscard]] Shape getShape() const {return _shape; };
            [[nodiscard]] std::list< std::shared_ptr<Jet> > &getJetsList() { return _jets_list; }
            [[nodiscard]] const std::shared_ptr<Unit> getEnemyTarget() { return _enemy_target; }
            void setEnemyTarget(std::shared_ptr<Unit> new_target) { _enemy_target = new_target; }
    };
}
#endif