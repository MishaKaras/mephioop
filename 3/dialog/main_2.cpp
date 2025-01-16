#include <dialog.hpp>

#include <iostream>
#include <vector>
#include <string>
#include <unordered_set>
#include <random>
#include <algorithm>
#include <chrono>

using namespace Model;

std::vector<std::string> genNames(size_t size);
void generateUnits(Mission &mission, size_t team_size);

int main() {
    std::vector<size_t> sizes = {10, 50, 100, 500, 1000, 5000, 10000};

    for (const auto size : sizes)
    {
        std::cout << "Размер таблицы: " << size << std::endl << std::endl;

        Mission mission;
        generateUnits(mission, size);
        Mission mission2;
        generateUnits(mission2, size);
        Mission mission3;
        generateUnits(mission3, size);
        
        std::cout << "\nМИССИЯ СГЕНЕРИРОВАНА\n";

        std::cout << "Обычный метод\n";
        auto start = std::chrono::steady_clock::now();
        mission.update(1.0);
        auto end = std::chrono::steady_clock::now();
        
        std::chrono::duration<double> elapsed_seconds = end - start;
        std::cout << "Время работы: " << elapsed_seconds.count() << " секунд.\n";


        std::cout << "Многопоток 1\n";
        start = std::chrono::steady_clock::now();
        mission2.update_poly(1.0);
        end = std::chrono::steady_clock::now();
        
        std::chrono::duration<double> elapsed_seconds_2 = end - start;
        std::cout << "Время работы: " << elapsed_seconds_2.count() << " секунд.\n";

        std::cout << "Многопоток 2\n";
        start = std::chrono::steady_clock::now();
        mission3.update_poly_2(1.0);
        end = std::chrono::steady_clock::now();
        
        std::chrono::duration<double> elapsed_seconds_3 = end - start;
        std::cout << "Время работы: " << elapsed_seconds_3.count() << " секунд.\n\n\n";
    }

}

void generateUnits(Mission &mission, size_t team_size) {
    auto &team_1 = mission.getTeam(Team::First);
    auto &team_2 = mission.getTeam(Team::Second);
    double x = (-10.0) * (team_size / 2);
    double y = 0.0;
    double y2 = 50.0;

    std::vector<std::string> names = genNames(team_size);

    std::vector<std::string> names2 = genNames(team_size);

    for (size_t i = 0; i < team_size; ++i) {
        std::vector<std::shared_ptr<Weapon>> weapons;
        Gun g(300, 0.8, 500, 10);
        RocketLauncher r(1000, 1000, 1, 20);
        weapons.emplace_back(std::make_shared<Gun>(g));
        weapons.emplace_back(std::make_shared<RocketLauncher>(r));
        RadioDetection jet(1000, 1000, 0, 100, 1, 1, 1, 1, weapons, Coordinates(x, y), 1000, 0.7);

        Unit unit1(Coordinates(x, y), Shape::Column, {std::make_shared<RadioDetection>(jet)});
        team_1.add(names[i], std::make_shared<Unit>(unit1));


        std::vector<std::shared_ptr<Weapon>> weapons2;
        Gun g2(10, 0.8, 10, 3);
        weapons2.emplace_back(std::make_shared<Gun>(g2));
        RadioDetection jet2(100, 100, 0, 100, 1, 1, 0, 0, weapons2, Coordinates(x, y2), 10, 0.9);

        Unit unit2(Coordinates(x, y2), Shape::Column, {std::make_shared<RadioDetection>(jet2)});
        team_2.add(names2[i], std::make_shared<Unit>(unit2));

        x += 10;
    }
}

std::vector<std::string> genNames(size_t size) {
    std::unordered_set<std::string> uniqueWords; // Множество для хранения уникальных слов
    std::vector<std::string> words; // Вектор для хранения результата
    std::string alphabet = "abcdefghijklmnopqrstuvwxyz"; // Алфавит
    std::random_device rd; // Генератор случайных чисел
    std::mt19937 gen(rd()); // Инициализация генератора

    // Определяем минимальную длину слова
    size_t wordLength = 1;
    while (std::pow(alphabet.size(), wordLength) < size) {
        ++wordLength; // Увеличиваем длину слова, пока не достигнем необходимого количества уникальных слов
    }

    // Генерация уникальных слов
    while (uniqueWords.size() < size) {
        std::string word;
        for (size_t i = 0; i < wordLength; ++i) {
            word += alphabet[std::uniform_int_distribution<>(0, alphabet.size() - 1)(gen)];
        }
        uniqueWords.insert(word); // Добавляем слово в множество, если оно уникально
    }

    // Копируем уникальные слова в вектор
    words.assign(uniqueWords.begin(), uniqueWords.end());
    return words;
}

