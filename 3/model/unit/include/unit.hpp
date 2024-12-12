#ifndef UNIT_HPP
#define UNIT_HPP
#include "enums.hpp"
#include "model/Jet/include/jet.hpp"
#include <list>
#include <memory>
#include <algorithm>
#include <climits>
namespace Model {
    class Unit {
        protected:
            Coordinates _coordinates;
            std::list< std::shared_ptr<Jet> > _jets_list;
            Shape _shape;
            Coordinates _target_coordinates;
        public:
            void addJet(std::shared_ptr<Jet> new_jet);
            void deleteJet(const std::shared_ptr<Jet> &delete_jet);
            //bool deleteJet(size_t position);
            double getDetectionRadius() const;
            double getMaskRate() const;
            unsigned short getJetsCount() const;
            unsigned short getAliveJetsCount() const;
            bool isDestroyed() const;
            //void updateSkills(std::shared_ptr<Jet> new_jet);
            double getSpeed();
            void update(double delta_time); // Изменяет координаты каждого самолета
            // Orders
            void stay();
            void move(Coordinates &destination);
            void attack_unit(std::shared_ptr<Unit> enemy_unit);
            void attack_jet(/*std::shared_ptr<Unit> enemy_unit, */std::shared_ptr<Jet> enemy_jet, WeaponType w_type);
            //void attack_jet(Unit &enemy_unit, size_t enemy_jet_position);
            
            
            std::shared_ptr<Unit> merge(std::shared_ptr<Unit> other_unit); // merge with other unit

            [[nodiscard]] Coordinates getCoordinates() const {return _coordinates; };
            [[nodiscard]] Shape getShape() const {return _shape; };
            [[nodiscard]] std::list< std::shared_ptr<Jet> > getJetsList() const { return _jets_list; }

    };
}
#endif