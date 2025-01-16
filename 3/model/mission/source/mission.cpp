#include <mission.hpp>

namespace Model {

    Mission::Mission() : _first_team(), _second_team(), _first_rebs(), _second_rebs() {}

    Mission::Mission(const Table<std::string, std::shared_ptr<Unit>>& first_team,
                    const Table<std::string, std::shared_ptr<Unit>>& second_team) : _first_team(first_team), _second_team(second_team)
    {
        // Инициализация векторов REB для первой команды
        for (const auto& [unit_name, unit_ptr] : _first_team) {
            for (auto& jet : unit_ptr->getJetsList()) {
                if (jet->getType() == JetType::REB)
                    _first_rebs.push_back(std::dynamic_pointer_cast<REB>(jet));
            }
        }

        // Инициализация векторов REB для второй команды
        for (const auto& [unit_name, unit_ptr] : _second_team) {
            for (auto& jet : unit_ptr->getJetsList()) {
                if (jet->getType() == JetType::REB)
                    _second_rebs.push_back(std::dynamic_pointer_cast<REB>(jet));
            }
        }
    }

    void Mission::addUnit(Team team_number, const string& unit_name, std::shared_ptr<Unit> new_unit) {
        if (new_unit == nullptr)
            throw std::invalid_argument("Invalid new unit.");
        auto& team = getTeam(team_number);

        // if (team.find(unit_name) != team.end())
        //     throw std::invalid_argument("Unit with this name already exists.");
        team.add(unit_name, new_unit);

        // Добавляем новые РЭБ в вектор
        auto& rebs = getRebs(team_number);
        for (auto jet : new_unit->getJetsList()) {
            if (jet->getType() == JetType::REB)
                rebs.push_back(std::dynamic_pointer_cast<REB>(jet));
        }
    }

    //Model::Table<std::string, std::shared_ptr<Model::Unit>>::Iterator Mission::deleteUnit(Team team_number, string unit_name) {
    void Mission::deleteUnit(Team team_number, string unit_name) {
        auto& team = getTeam(team_number);
        auto it = team.find(unit_name);
        if (it == team.end())
            throw std::invalid_argument("There is no unit with this name.");
        
        // Удаляем РЭБ из вектора
        auto& rebs = getRebs(team_number);
        for (auto jet : it->second->getJetsList()) {
            if (jet->getType() != JetType::REB)
                continue;
            auto reb_it = std::find(rebs.begin(), rebs.end(), std::dynamic_pointer_cast<REB>(jet));
            if (reb_it != rebs.end())
                rebs.erase(reb_it);
        }
        auto new_it = team.erase(it);
    }
    
    void Mission::addJet(Team team_number, std::shared_ptr<Jet> new_jet, string unit_name) {
        auto& team = getTeam(team_number);

        auto it = team.find(unit_name);
        if (it == team.end()) {
            auto new_unit = std::make_shared<Unit>(); // Создаем новое звено
            new_unit->addJet(new_jet);                // Добавляем самолет в звено               
            team.add(unit_name, new_unit);            // Добавляем звено в команду
        }
        else
            it->second->addJet(new_jet);
        
        // Если самолет - REB, добавляем его в список REB
        if (new_jet->getType() == JetType::REB) {
            auto& rebs = (team_number == Team::First) ? _first_rebs : _second_rebs;
            rebs.push_back(std::dynamic_pointer_cast<REB>(new_jet));
        }
    }
    
    void Mission::deleteJet(Team team_number, string unit_name, std::shared_ptr<Jet> delete_jet) {
        auto &team = getTeam(team_number);
        auto it = team.find(unit_name);
        if (it == team.end()) 
            throw std::invalid_argument("There is no unit with this name.");

        auto& unit = it->second;
        unit->deleteJet(delete_jet);

        if (delete_jet->getType() == JetType::REB) {
            auto &rebs = (team_number == Team::First) ? _first_rebs : _second_rebs;
            auto reb_it = std::find(rebs.begin(), rebs.end(), std::dynamic_pointer_cast<REB>(delete_jet));
            if (reb_it != rebs.end()) {
                rebs.erase(reb_it);
            }

        }
    }

    std::list< std::shared_ptr<Jet> >::iterator Mission::deleteJet(Team team_number, std::list< std::shared_ptr<Jet> > &jet_list, std::list< std::shared_ptr<Jet> >::iterator jetIt) {
        if ((*jetIt)->getType() == JetType::REB) {
            auto &rebs = (team_number == Team::First) ? _first_rebs : _second_rebs;
            auto reb_it = std::find(rebs.begin(), rebs.end(), std::dynamic_pointer_cast<REB>(*jetIt));
            if (reb_it != rebs.end()) {
                rebs.erase(reb_it);
            }
        }
        auto new_it = jet_list.erase(jetIt);
        return new_it;
    }
    
    
    void Mission::updateDebuffs(Team team_number) {
        auto& team = getTeam(team_number);
        auto& enemy_rebs = (team_number == Team::First) ? _second_rebs : _first_rebs;

        for (auto it = team.begin(); it != team.end(); ++it)
        {
            auto unit = it->second;
            for (auto &jet : unit->getJetsList()) {
                double result_debuff = 1.0;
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

    void Mission::updateDebuffs_poly(Team team_number) {
        auto& team = getTeam(team_number);
        auto& enemy_rebs = (team_number == Team::First) ? _second_rebs : _first_rebs;

        size_t nThreads = std::min(std::thread::hardware_concurrency(), static_cast<unsigned>(team.size()));
        if (nThreads == 0)
            nThreads = 1;
        
        std::vector<std::thread> threads;
        std::mutex update_mtx;
        size_t chunk_size = team.size() / nThreads;
        size_t reminder = team.size() % nThreads;
        auto it = team.begin();
        for (size_t i = 0; i < nThreads; i++)
        {
            size_t current_chunk_size = chunk_size + (i < reminder ? 1 : 0);
            auto chunk_begin = it;
            for (size_t j = 0; j < current_chunk_size && it != team.end(); ++i) 
                ++it;
            auto chunk_end = it;

            threads.emplace_back([&, chunk_begin, chunk_end]() {
                for (auto chunk_it = chunk_begin; chunk_it != chunk_end; ++chunk_it)
                {
                    auto unit = chunk_it->second;
                    for (auto &jet : unit->getJetsList()) {
                        double result_debuff = 1.0;
                        {
                            std::lock_guard<std::mutex> lock(update_mtx);
                            for (const auto &enemy : enemy_rebs) {
                                double distance = jet->getCoordinates().distance(enemy->getCoordinates());
                                if (distance > enemy->getDetectionRadius())
                                    continue;
                                result_debuff = std::min(result_debuff, enemy->getRebRate());                    
                            }
                        }

                        jet->setDebuff(result_debuff);
                    }
                }
            });
        }

        for (auto &th : threads) 
            th.join();
    }

    void Mission::removeDeadJets(Team team_number) {
        auto& team = getTeam(team_number);
        //auto& rebs = (team_number == Team::First) ? _first_rebs : _second_rebs;

        // Очистка мертвых самолетов из звеньев
        for (auto it = team.begin(); it != team.end(); ) {
            auto& unit = it->second;
            auto& jets = unit->getJetsList();

            for (auto jetIt = jets.begin(); jetIt != jets.end(); ) {
                if ((*jetIt)->isDestroyed()) {    // Удаляем из списка самолетов
                    jetIt = deleteJet(team_number, jets, jetIt);
                }
                else
                    ++jetIt;
            }

            // Если звено пустое, удаляем его из таблицы
            if (jets.empty())
                it = team.erase(it);
            else
                ++it;
        }
    }

    void Mission::removeDeadJets_poly(Team team_number) {
        auto& team = getTeam(team_number);
        auto& rebs = (team_number == Team::First) ? _first_rebs : _second_rebs;

        size_t nThreads = std::min(std::thread::hardware_concurrency(), static_cast<unsigned>(team.size()));
        if (nThreads == 0)
            nThreads = 1;
        
        std::vector<std::thread> threads;
        std::mutex team_mtx;
        std::mutex rebs_mtx;
        size_t chunk_size = team.size() / nThreads;
        size_t reminder = team.size() % nThreads;
        auto it = team.begin();

        for (size_t i = 0; i < nThreads; i++)
        {
            auto chunk_start = it;
            size_t current_chunk_size = chunk_size + (i < reminder ? 1 : 0);
            for (size_t j = 0; j < current_chunk_size && it != team.end(); ++j)
                ++it;
            auto chunk_end = it;

            threads.emplace_back([&, chunk_start, chunk_end]() {
                for (auto chunk_it = chunk_start; chunk_it != chunk_end; ) {
                    auto& unit = chunk_it->second;
                    auto& jets = unit->getJetsList();

                    for (auto jetIt = jets.begin(); jetIt != jets.end(); ) {
                        if ((*jetIt)->isDestroyed()) {
                            // Удаляем из списка REB
                            if ((*jetIt)->getType() == JetType::REB) {
                                std::lock_guard<std::mutex> lock(rebs_mtx);
                                auto reb_it = std::find(rebs.begin(), rebs.end(), std::dynamic_pointer_cast<REB>(*jetIt));
                                if (reb_it != rebs.end())
                                    rebs.erase(reb_it);
                            }

                            //Удаляем из звена
                            jetIt = jets.erase(jetIt);
                        }
                        else
                            jetIt++;
                    }
                    
                    {
                        //Удаляем пустое звено
                        std::lock_guard<std::mutex> lock(team_mtx);
                        if (jets.empty()) {
                            chunk_it = team.erase(chunk_it);
                        }
                        else
                            chunk_it++;
                    }

                    // if (jets.empty()) {
                    //     std::lock_guard<std::mutex> lock(team_mtx);
                    //     chunk_it = team.erase(chunk_it);
                    // }
                    // else
                    //     chunk_it++;
                }
            });
        }
        
        for (auto &th : threads) 
            th.join();
    }


    void Mission::setTargets(Team team_number) {
        auto& team = getTeam(team_number);
        auto& enemyTeam = getTeam((team_number == Team::First) ? Team::Second : Team::First);
        for (auto unitIt = team.begin(); unitIt != team.end(); ++unitIt) {
            auto unit = unitIt->second;
            auto current_target = unit->getEnemyTarget();
            if (current_target && !current_target->isDestroyed())
                continue;
            else {
                std::shared_ptr<Unit> new_target = nullptr;
                double minDist = std::numeric_limits<double>::max();
                for (auto enemyUnitIt = enemyTeam.begin(); enemyUnitIt != enemyTeam.end(); ++enemyUnitIt) {
                    auto enemy_unit = enemyUnitIt->second;
                    double distance = unit->getCoordinates().distance(enemy_unit->getCoordinates());
                    if (distance - unit->getDetectionRadius() < EPSYLON && 
                        distance - minDist < EPSYLON) {
                        minDist = distance;
                        new_target = enemy_unit;
                    }
                }
                unit->setEnemyTarget(new_target);
                if (team_number == Team::First && new_target != nullptr) {
                    Coordinates new_target_coordinates = new_target->getCoordinates();
                    unit->move(new_target_coordinates);
                }
                else
                    unit->stay();
            }
        }
    }

    void Mission::setTargets_poly(Team team_number) {
        auto& team = getTeam(team_number);
        auto& enemyTeam = getTeam((team_number == Team::First) ? Team::Second : Team::First);

        size_t nThreads = std::min(std::thread::hardware_concurrency(), static_cast<unsigned>(team.size()));
        if (nThreads == 0)
            nThreads = 1;
        
        size_t chunk_size = team.size() / nThreads;
        size_t reminder = team.size() % nThreads;
        std::vector<std::thread> threads;
        std::mutex enemy_mutex;

        auto it = team.begin();
        for (size_t i = 0; i < nThreads; i++)
        {
            auto chunk_start = it;
            size_t current_chunk_size = chunk_size + (i < reminder ? 1 : 0);
            for(size_t j = 0; j < current_chunk_size && it != team.end(); ++j)
                it++;
            auto chunk_end = it;

            threads.emplace_back([&, chunk_start, chunk_end]() {
                for (auto unitIt = chunk_start; unitIt != chunk_end; ++unitIt) {
                    auto unit = unitIt->second;
                    auto current_target = unit->getEnemyTarget();
                    if (current_target && !current_target->isDestroyed())
                        continue;
                    
                    std::shared_ptr<Unit> new_target = nullptr;
                    double minDist = std::numeric_limits<double>::max();

                    {
                        std::lock_guard<std::mutex> lock(enemy_mutex);
                        for (auto enemyUnitIt = enemyTeam.begin(); enemyUnitIt != enemyTeam.end(); ++enemyUnitIt) {
                            auto enemy_unit = enemyUnitIt->second;
                            double distance = unit->getCoordinates().distance(enemy_unit->getCoordinates());
                            if (distance - unit->getDetectionRadius() < EPSYLON && 
                                distance - minDist < EPSYLON) {
                                minDist = distance;
                                new_target = enemy_unit;
                            }
                        }
                    }

                    unit->setEnemyTarget(new_target);
                    if (team_number == Team::First && new_target != nullptr) {
                        Coordinates new_target_coordinates = new_target->getCoordinates();
                        unit->move(new_target_coordinates);
                    }
                    else
                        unit->stay();
                }
            });
        }
        
        for (auto& thread : threads)
            thread.join();
    }


    void Mission::updateUnits_poly(Team team_number, double delta_time) {
        auto &team = getTeam(team_number);
        size_t nThreads = std::min(std::thread::hardware_concurrency(), static_cast<unsigned>(team.size()));
        if (nThreads == 0)
            nThreads = 1;
        size_t chunk_size = team.size() / nThreads;
        size_t reminder = team.size() % nThreads;
        std::vector<std::thread> threads;
        std::mutex mtx;

        auto it = team.begin();
        for (size_t i = 0; i < nThreads; ++i) {
            auto chunk_start = it;
            size_t current_chunk_size = chunk_size + (i < reminder ? 1 : 0);
            for (size_t j = 0; j < current_chunk_size && it != team.end(); ++j)
                it++;
            auto chunk_end = it;

            threads.emplace_back([&, chunk_start, chunk_end]() {
                for (auto chunk_it = chunk_start; chunk_it != chunk_end; ++chunk_it) {
                    std::lock_guard<std::mutex> lock(mtx);
                    auto& unit = chunk_it->second;
                    unit->update(delta_time);
                }
            });
        }

        for (auto &th : threads)
            th.join();
    }


    void Mission::updateUnits(Team team_number, double delta_time) {
        auto &team = getTeam(team_number);
        for (auto it = team.begin(); it != team.end(); ++it) {
            auto &unit = it->second;
            unit->update(delta_time);
        }
    }


    void Mission::update(double delta_time) {
        // Обновляем дебаффы от РЭБ
        updateDebuffs(Team::First);
        updateDebuffs(Team::Second);

        // Устанавливаем новые цели для атаки
        setTargets(Team::First);
        setTargets(Team::Second);
        
        // Обновляем состояния звеньев
        updateUnits(Team::First, delta_time);
        updateUnits(Team::Second, delta_time);

        // Удаляем мертвые самолеты и звенья
        removeDeadJets(Team::First);
        removeDeadJets(Team::Second);
    }

    // Первый вариант реализации многопоточки (внутри каждого отдельного метода обработки)
    void Mission::update_poly(double delta_time) {
        // Обновляем дебаффы от РЭБ
        updateDebuffs_poly(Team::First);
        updateDebuffs_poly(Team::Second);

        // Устанавливаем новые цели для атаки
        setTargets_poly(Team::First);
        setTargets_poly(Team::Second);
        
        // Обновляем состояния звеньев
        updateUnits_poly(Team::First, delta_time);
        updateUnits_poly(Team::Second, delta_time);

        // Удаляем мертвые самолеты и звенья
        // removeDeadJets(Team::First);
        // removeDeadJets(Team::Second);

        auto future_removeDeads_1 = std::async(std::launch::async, [&]() { removeDeadJets(Team::First); });
        auto future_removeDeads_2 = std::async(std::launch::async, [&]() { removeDeadJets(Team::Second); });

        future_removeDeads_1.get();
        future_removeDeads_2.get();
    }

    // Второй вариант реализации многопоточки (в самом update)
    void Mission::update_poly_2(double delta_time) {
        auto future_updateDebuffs_1 = std::async(std::launch::async, [&]() { updateDebuffs(Team::First); });
        auto future_updateDebuffs_2 = std::async(std::launch::async, [&]() { updateDebuffs(Team::Second); });

        future_updateDebuffs_1.get();
        future_updateDebuffs_2.get();
        
        auto future_setTagets_1 = std::async(std::launch::async, [&]() { setTargets(Team::First); });
        auto future_setTagets_2 = std::async(std::launch::async, [&]() { setTargets(Team::Second); });

        future_setTagets_1.get();
        future_setTagets_2.get();

        auto future_updateUnits_1 = std::async(std::launch::async, [&]() {
            for (auto it = _first_team.begin(); it != _first_team.end(); ++it) {
                auto &unit = it->second;
                unit->update(delta_time);
            }
        });
        auto future_updateUnits_2 = std::async(std::launch::async, [&]() {
            for (auto it = _second_team.begin(); it != _second_team.end(); ++it) {
                auto &unit = it->second;
                unit->update(delta_time);
            }
        });

        future_updateUnits_1.get();
        future_updateUnits_2.get();

        auto future_removeDeads_1 = std::async(std::launch::async, [&]() { removeDeadJets(Team::First); });
        auto future_removeDeads_2 = std::async(std::launch::async, [&]() { removeDeadJets(Team::Second); });

        future_removeDeads_1.get();
        future_removeDeads_2.get();
    }
}