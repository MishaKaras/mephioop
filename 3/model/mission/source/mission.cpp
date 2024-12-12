#include "model/mission/include/mission.hpp"

namespace Model {
    void Mission::updateDebuffs(std::unordered_map< string, std::shared_ptr<Unit> > &team, std::vector<std::shared_ptr<REB>> &enemy_rebs) {
        for (auto it = team.begin(); it != team.end(); ++it)
        {
            auto unit = it->second;
            for (auto &jet : unit->getJetsList()) {
                double result_debuff = 1;
                for (const auto &enemy : enemy_rebs) {
                    double distance = jet->getCoordinates().distance(enemy->getCoordinates());
                    if (distance > enemy->getDetectionRadius())
                        continue;
                    result_debuff = std::min(result_debuff, enemy->getRebRate());                    
                }
                jet->setDebuff(result_debuff);
            }
        }
    }

    void Mission::update(double delta_time) {
        // Сделать что-то (например, удалить из звеньев уничтоженные самолеты)

        updateDebuffs(_first_team, _second_rebs);
        updateDebuffs(_second_team, _first_rebs);
        
    }
}