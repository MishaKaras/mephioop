#ifndef MISSION_HPP
#define MISSION_HPP
#include <iostream>
#include <vector>
#include <enums.hpp>
#include <unit.hpp>
#include <reb.hpp>
#include <table.hpp>

#include <thread>
#include <future>
#include <mutex>

namespace Model {
    using std::string;
    class Mission {
        private:
            Table< string, std::shared_ptr<Unit> > _first_team;
            Table< string, std::shared_ptr<Unit> > _second_team;
            std::vector<std::shared_ptr<REB>> _first_rebs;      // Все самолеты класса REB первой команды
            std::vector<std::shared_ptr<REB>> _second_rebs;      // Все самолеты класса REB второй команды

        public:
            Mission();
            Mission(const Table<std::string, std::shared_ptr<Unit>>& first_team,
                    const Table<std::string, std::shared_ptr<Unit>>& second_team);
            void addUnit(Team team_number, const string& unit_name, std::shared_ptr<Unit> new_unit);
            void deleteUnit(Team team_number, string unit_name);
            void addJet(Team team_number, std::shared_ptr<Jet> new_jet, string unit_name);
            std::list< std::shared_ptr<Jet> >::iterator deleteJet(Team team_number, std::list< std::shared_ptr<Jet> > &jet_list, std::list< std::shared_ptr<Jet> >::iterator jetIt);
            void deleteJet(Team team_number, string unit_name, std::shared_ptr<Jet> delete_jet);

            void update(double delta_time);
            void update_poly(double delta_time);
            void update_poly_2(double delta_time);
            
            void updateDebuffs(Team team);
            void updateDebuffs_poly(Team team);
            
            void removeDeadJets(Team team);
            void removeDeadJets_poly(Team team);
            
            void setTargets(Team team);
            void setTargets_poly(Team team);

            void updateUnits(Team team, double delta_time);
            void updateUnits_poly(Team team, double delta_time);


            Table< string, std::shared_ptr<Unit> >& getTeam(Team team_number) {
                return (team_number == Team::First) ? _first_team : _second_team;
            }
            
            std::vector<std::shared_ptr<REB>>& getRebs(Team team_number) {
                return (team_number == Team::First) ? _first_rebs : _second_rebs;
            }
    };
}
#endif