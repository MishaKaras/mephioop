#ifndef MISSION_HPP
#define MISSION_HPP
#include <iostream>
#include <vector>
#include "../../enums/include/enums.hpp"
#include "../../unit/include/unit.hpp"
#include "../../jet_types/REB/include/reb.hpp"
#include "../../table/include/table.hpp"
namespace Model {
    using std::string;
    class Mission {
        private:
            Table< string, std::shared_ptr<Unit> > _first_team;
            Table< string, std::shared_ptr<Unit> > _second_team;
            std::vector<std::shared_ptr<REB>> _first_rebs;      // Все самолеты класса REB первой команды
            std::vector<std::shared_ptr<REB>> _second_rebs;      // Все самолеты класса REB второй команды

            // Вспомогательный метод получения ссылки на нужную команду
            Table< string, std::shared_ptr<Unit> >& getTeam(Team team_number) {
                return (team_number == Team::First) ? _first_team : _second_team;
            }

        public:
            void addUnit(Team team_number, const string& unit_name, std::shared_ptr<Unit> new_unit);
            void deleteUnit(Team team_number, string unit_name);
            //Model::Table<std::string, std::shared_ptr<Model::Unit>>::Iterator deleteUnit(Team team_number, string unit_name);
            void addJet(Team team_number, std::shared_ptr<Jet> new_jet, string unit_name);
            std::list< std::shared_ptr<Jet> >::iterator deleteJet(Team team_number, std::list< std::shared_ptr<Jet> > &jet_list, std::list< std::shared_ptr<Jet> >::iterator jetIt);
            void deleteJet(Team team_number, string unit_name, std::shared_ptr<Jet> delete_jet);
            void battle(std::vector<Unit> first_squadron, std::vector<Unit> second_squadron);   // ?
            void tryAttack(std::shared_ptr<Jet> attack_jet, std::shared_ptr<Jet> defence_jet);  // ?
            void update(double delta_time);
            void updateDebuffs(Team team);
            void removeDeadJets(Team team);
            void setTargets(Team team);

            void saveToJson(const std::string& filename) const;
            void loadFromJson(const std::string& filename);
            
    };
}
#endif