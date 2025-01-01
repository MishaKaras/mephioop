#include <dialog.hpp>

using namespace Model;

bool isCompleted(Mission &mission);
int winner(Mission &mission);

int main() {
    Mission mission;
    std::cout << "СИМУЛЯЦИЯ СРАЖЕНИЙ ЭСКАДРИЛИЙ\n\n";

    std::cout << "\n>>> Стадия 1. Создание эскадрилий <<<\n";

    Dialog::setupTeam(mission, Team::First, std::cin);
    Dialog::setupTeam(mission, Team::Second, std::cin);
    
    
    std::cout << "\n>>> Стадия 2. Сражение <<<\n";
    Dialog::printMissionState(mission);

    int i = 1;

    while (!isCompleted(mission))
    {
        std::cout << "\n\n ХОД № " << i++ << std::endl;
        mission.update(1);
        Dialog::moveUnits(mission, std::cin);
        Dialog::printMissionState(mission);
        // if (i == 5)
        //     return 0;
    }
    
    int win = winner(mission);
    switch (win)
    {
    case 0:
        std::cout << "\n !!! НИЧЬЯ !!! \n";
        break;
    case 1:
        std::cout << "\n !!! Победа команды АТАКИ !!! \n";
        break;
    case 2:
        std::cout << "\n !!! Победа команды ЗАЩИТЫ !!! \n";
        break;
    }

    std::cout << "\n>>> СИМУЛЯЦИЯ ОКОНЧЕНА <<<\n";
}

bool isCompleted(Mission &mission) {
    auto& first = mission.getTeam(Team::First);
    auto& second = mission.getTeam(Team::Second);
    return first.empty() || second.empty();
}

int winner(Mission &mission) {
    auto& first = mission.getTeam(Team::First);
    auto& second = mission.getTeam(Team::Second);
    if (first.empty() && second.empty())
        return 0;
    else if (first.empty())
        return 2;
    else
        return 1;    
}