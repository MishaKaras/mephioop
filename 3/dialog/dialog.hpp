#include <iostream>
#include <memory>
#include <vector>
#include "mission.hpp"
#include "unit.hpp"
#include "jet.hpp"
#include <mask.hpp>
#include <pro.hpp>
#include <radiodetection.hpp>
#include <reb.hpp>
#include <scout.hpp>
#include "weapon.hpp"
#include "gun.hpp"
#include "rlauncher.hpp"
#include "table.hpp"

using namespace Model;

class Dialog {
    public:
        static int getInt(std::istream& in, int min = std::numeric_limits<int>::lowest(), int max = std::numeric_limits<int>::max()) {
            int value;
            while (true) {
                std::cout << "Введите число: ";
                in >> value;

                if (in.eof() || in.bad()) {
                    std::cout << "Ошибка ввода. Завершение программы.\n";
                    exit(1);
                }

                if (in.fail() || value < min || value > max) {
                    in.clear(); // Сброс состояния ошибки
                    in.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // Очистка ввода
                    std::cout << "Пожалуйста, введите число в диапазоне от " << min << " до " << max << ".\n";
                } else {
                    std::cin.ignore(1);
                    return value;
                }
            }
        }

        static double getDouble(std::istream& in, double min = std::numeric_limits<double>::lowest(), double max = std::numeric_limits<double>::max()) {
            double value;
            while (true) {
                std::cout << "Введите число: ";
                in >> value;

                if (in.eof() || in.bad()) {
                    std::cout << "Ошибка ввода. Завершение программы.\n";
                    exit(1);
                }

                if (in.fail() || value < min || value > max) {
                    in.clear(); // Сброс состояния ошибки
                    in.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // Очистка ввода
                    std::cout << "Пожалуйста, введите число в диапазоне от " << min << " до " << max << ".\n";
                } else {
                    std::cin.ignore(1);
                    return value;
                }
            }
        }



        static std::shared_ptr<Jet> createJet(std::istream& in);
        static void setupTeam(Mission &mission, Team team, std::istream& in);
        static std::shared_ptr<Unit> createUnit(std::istream& in);
        static std::shared_ptr<Weapon> createWeapon(std::istream& in, WeaponType w_type);
        static void printMissionState(Mission &mission);
        static void printTeamState(Mission &mission, Team team_number);
        static void printUnitState(std::shared_ptr<Unit> unit);
        static void printJetState(std::shared_ptr<Jet> jet);
        static void moveUnits(Mission &mission, std::istream& in);
};