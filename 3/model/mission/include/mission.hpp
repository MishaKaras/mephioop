#ifndef MISSION_HPP
#define MISSION_HPP
#include <iostream>
#include <vector>
#include "model/table/include/table.hpp"
#include "model/enums/include/enums.hpp"
namespace Model {
    using std::string;
    class Mission {
        private:
            std::unordered_map< string, std::shared_ptr<Unit> > first_team;
            std::unordered_map< string, std::shared_ptr<Unit> > second_team;
        public:
            bool addUnit(Team team_number, std::shared_ptr<Unit> new_unit);
            bool deleteUnit(Team team_number, string unit_name);
            bool addJet(Team team_number, std::shared_ptr<Jet> new_jet, string unit_name);
            bool addJet(Team team_number, std::shared_ptr<Jet> new_jet); // new Unit for Jet
            bool deleteJet(Team team_number, string unit_name, size_t position);
            //bool deleteJet(Team team_number, string unit_name, std::shared_ptr<Jet> delete_jet);
            void battle(std::vector<Unit> first_squadron, std::vector<Unit> seconf_squadron);
    };
}
#endif