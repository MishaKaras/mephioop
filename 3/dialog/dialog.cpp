#include <dialog.hpp>


void Dialog::printMissionState(Mission &mission) {
    std::cout << "\n--- Состояние команды атаки ---\n";
    printTeamState(mission, Team::First);
    std::cout << "\n--- Состояние команды защиты ---\n";
    printTeamState(mission, Team::Second);
    std::cout << std::endl;
}

void Dialog::printTeamState(Mission &mission, Team team_number) {
    auto& team = mission.getTeam(team_number);
    
    std::cout << "Осталось звеньев: " << team.size() << std::endl;
    
    for (const auto& [name, unit] : team) {
        std::cout << "Позывной: " << name << std::endl;
        printUnitState(unit);
    }

}

void Dialog::printUnitState(std::shared_ptr<Unit> unit) {
    std::cout << "Текущие кординаты:\n";
    std::cout << "\tX: " << unit->getCoordinates().x << std::endl;
    std::cout << "\tY: " << unit->getCoordinates().y << std::endl;
    

    std::cout << "Скорость: ";
    if (unit->getCoordinates() == unit->getTargetCoordinates())
        std::cout << "0\n";
    else
        std::cout << unit->getSpeed() << std::endl;

    std::cout << "Координаты цели:\n";
    std::cout << "\tX: " << unit->getTargetCoordinates().x << std::endl;
    std::cout << "\tY: " << unit->getTargetCoordinates().y << std::endl;

    std::cout << "Радиус радиообнаружения звена: " << unit->getDetectionRadius() << std::endl;

    std::cout << "Осталось самолетов в звене: " << unit->getAliveJetsCount() << std::endl;
    auto &list = unit->getJetsList();
    int i = 1;
    for (const auto &jet : list) {
        std::cout << i << ")\n";
        printJetState(jet);
    }

    if (unit->getEnemyTarget() != nullptr)
        std::cout << "Цель есть.\n";
    else
        std::cout << "Цели нет.\n";
}

void Dialog::printJetState(std::shared_ptr<Jet> jet) {
    std::cout << "Тип: ";
    switch (jet->getType())
    {
    case JetType::Mask:
        std::cout << "Маскировщик\n";
        break;
    case JetType::REB:
        std::cout << "РЭБ\n";
        break;
    case JetType::PRO:
        std::cout << "ПРО\n";
        break;
    case JetType::RadioDetection:
        std::cout << "Радиообнаружение\n";
        break;
    case JetType::Scout:
        std::cout << "Разведчик\n";
        break;
    }

    std::cout << "Текущие кординаты:\n";
    std::cout << "\tX: " << jet->getCoordinates().x << std::endl;
    std::cout << "\tY: " << jet->getCoordinates().y << std::endl;

    std::cout << "Здоровье: " << jet->getHealth() << " / " << jet->getMaxHealth() << std::endl;
    std::cout << "Скорость: " << jet->getSpeed() << " / " << jet->getMaxSpeed() << std::endl;

    std::cout << "Количество пушек: " << jet->getGunsAmount() << " / " << jet->getMaxGunsAmount() << std::endl;
    std::cout << "Количество ракетных установок: " << jet->getRocketLaunchersAmount() << " / " << jet->getMaxRocketLaunchersAmount() << std::endl;

    std::cout << "Радиус радиообнаружения: " << jet->getDetectionRadius() << std::endl;
    std::cout << "Текущий дебафф: " << jet->getDebuff() << std::endl;
}



void Dialog::setupTeam(Mission &mission, Team team, std::istream& in) {
    switch (team)
    {
    case Team::First:
        std::cout << "Создание команды Атаки\n";
        break;
    
    case Team::Second:
        std::cout << "Создание команды Защиты\n";
        break;
    }
    do
    {
        std::cout << "\n\t1) Добавить звено";
        std::cout << "\n\t2) Удалить звено";
        std::cout << "\n\t0) Завершить настройку\n";

        int stat = getInt(in, 0, 2);
        if (stat == 0)
            return;
        if (stat == 1) {
            try
            {
                std::cout << "Введите уникальное имя нового звена: ";
                string unit_name;
                std::getline(in, unit_name);
                if (in.bad() || in.eof())
                    throw std::invalid_argument("Unit name input error.");
                auto unit = createUnit(in);
                mission.addUnit(team, unit_name, unit);
            }
            catch(const std::invalid_argument& i_a)
            {
                std::cout << ">>>>> Ошибка создания звена (неверные данные)\n";
                std::cerr << i_a.what() << '\n';
            }
            catch(const std::runtime_error& r_e)
            {
                std::cout << ">>>>> Ошибка встаки звена в таблицу (runtime error)\n";
                std::cerr << r_e.what() << '\n';
            }
            catch(const std::exception& e)
            {
                throw e;
            }
        }
        if (stat == 2) {
            try
            {
            std::cout << "Введите имя удаляемого звена: ";
            string unit_name;
            std::getline(std::cin, unit_name);
            if (std::cin.eof() || std::cin.bad()) 
                throw std::invalid_argument("Unit name input error.");
            mission.deleteUnit(team, unit_name);
            }
            catch(const std::invalid_argument& ia)
            {
                std::cout << ">>>>> Ошибка удаления звена (неверные данные)\n";
                std::cerr << ia.what() << '\n';
            }
        }
    } while (true);
    
}

std::shared_ptr<Unit> Dialog::createUnit(std::istream& in) {
    std::cout << "\n--- Создание звена ---\n";

    
    std::cout << "Введите Координаты (x, y) звена: ";
    double x = getDouble(in);
    double y = getDouble(in);
    
    std::cout << "Выберите форму звена звена:\n";
    std::cout << "\t1) Линия\n";
    std::cout << "\t2) Колонна\n";
    std::cout << "\t3) Квадрат\n";
    std::cout << ">> ";
    int shape_type = getInt(in, 1, 3);
    Shape shape;
    switch (shape_type) {
        case 1:
            shape = Shape::Line;
            break;
        case 2:
            shape = Shape::Column;
            break;
        case 3:
            shape = Shape::Square;
            break;
        default:
            std::cout << "Неверный выбор формы.\n";
            return createUnit(in);
    }
    
    std::cout << "Введите количество самолетов в звене: ";
    int cnt = getInt(std::cin, 1, 4);
    std::list<std::shared_ptr<Jet>> jet_list;
    for (size_t i = 0; i < cnt; i++)
    {
        auto jet = createJet(in);
        jet_list.push_back(jet);
    }
    Unit res(Coordinates(x, y), shape, jet_list);
    return std::make_shared<Unit>(res);
}

std::shared_ptr<Jet> Dialog::createJet(std::istream& in) {
    std::cout << "\n--- Создание самолёта ---\n";
    
    std::cout << "Выберите тип самолёта:\n"
         << "1. Mask\n"
         << "2. PRO\n"
         << "3. REB\n"
         << "4. Radio detection\n"
         << "5. Scout\n";
    int jet_type = getInt(in, 1, 5);
    JetType type;
    // switch (jet_type) {
    //     case 1:
    //         type = JetType::Mask;
    //         break;
    //     case 2:
    //         type = JetType::PRO;
    //         break;
    //     case 3:
    //         type = JetType::REB;
    //         break;
    //     case 4:
    //         type = JetType::RadioDetection;
    //         break;
    //     case 5:
    //         type = JetType::Scout;
    //         break;
    //     default:
    //         std::cout << "Неверный выбор формы.\n";
    //         return createJet(in);
    // }

    std::cout << "Введите Координаты (x, y) самолета: ";
    double x = getDouble(in);
    double y = getDouble(in);

    std::cout << "Выберите количество здоровья: ";
    size_t health = static_cast<size_t>(getInt(in, 0));

    std::cout << "Выберите максимальную скорость: ";
    size_t max_speed = static_cast<size_t>(getInt(in, 0));
    std::cout << "Выберите текущую скорость: ";
    size_t speed = static_cast<size_t>(getInt(in, 0, max_speed));

    std::cout << "Выберите радиус радиообнаружения: ";
    double detect_radius = getDouble(in, 10, 1000);

    size_t max_guns = 0, guns_cnt = 0, max_rockets = 0, rockets_cnt = 0;
    if (jet_type != 5) {
        std::cout << "Выберите максимальное количество пушек (от 0 до 10): ";
        max_guns = static_cast<size_t>(getInt(in, 0, 10));
        std::cout << "Выберите количество пушек: ";
        guns_cnt = static_cast<size_t>(getInt(in, 0, max_guns));

        std::cout << "Выберите максимальное количество ракетниц (от 0 до 10): ";
        max_rockets = static_cast<size_t>(getInt(in, 0, 10));
        std::cout << "Выберите количество ракетниц: ";
        rockets_cnt = static_cast<size_t>(getInt(in, 0, max_guns));
    }
    else {
        std::cout << "Выберите максимальное количество пушек (от 0 до 4): ";
        max_guns = static_cast<size_t>(getInt(in, 0, 4));
        std::cout << "Выберите количество пушек: ";
        guns_cnt = static_cast<size_t>(getInt(in, 0, max_guns));
        
        std::cout << "На самолет-разведчик нельзя установить ракетницы.\n";
    }

    std::vector< std::shared_ptr<Weapon> > weapons;
    
    std::cout << "\n--- Добавление пушек ---\n";
    for (size_t i = 0; i < guns_cnt; i++)
    {
        std::cout << "Пушка №" << i + 1 << std::endl;
        auto gun = createWeapon(in, WeaponType::Gun);
        weapons.push_back(gun);
    }
    std::cout << "\n--- Пушки добавлены ---\n";

    std::cout << "\n--- Добавление ракетных установок ---\n";
    for (size_t i = 0; i < rockets_cnt; i++)
    {
        std::cout << "Ракетная установка №" << i + 1 << std::endl;
        auto r_l = createWeapon(in, WeaponType::RocketLauncher);
        weapons.push_back(r_l);
    }
    std::cout << "\n--- Ракетные установки добавлены ---\n";

    switch (jet_type)
    {
    case 1: { // Mask
        std::cout << "Введите коэффициент изменения процент попаданий пушки (от 0.1 до 1): ";
        double hit_chance_rate = getDouble(in, 0.1, 1);
        std::cout << "Введите коэффициент коэффициент уменьшения обнаружения (от 0.1 до 1): ";
        double detection_radius_decrease_rate = getDouble(in, 0.1, 1);
        Mask jet(health, health, speed, max_speed, max_guns, max_rockets, guns_cnt, rockets_cnt, weapons, Coordinates(x, y), detect_radius, hit_chance_rate, detection_radius_decrease_rate);
        return std::make_shared<Mask>(jet);
    }
    case 2: { // PRO
        std::cout << "Введите количество зарядов ПРО: ";
        size_t charges = static_cast<size_t>(getInt(in, 1, 100));
        std::cout << "Введите вероятность срабатывания ПРО (от 0.1 до 1): ";
        double probability = getDouble(in, 0.1, 1);
        PRO jet(health, health, speed, max_speed, max_guns, max_rockets, guns_cnt, rockets_cnt, weapons, Coordinates(x, y), detect_radius, charges, charges, probability);
        return std::make_shared<PRO>(jet);
    }
    case 3: { // REB
        std::cout << "Введите коэффициент РЭБ (от 0.1 до 1): ";
        double reb_rate = getDouble(in, 0.1, 1);
        REB jet(health, health, speed, max_speed, max_guns, max_rockets, guns_cnt, rockets_cnt, weapons, Coordinates(x, y), detect_radius, reb_rate);
        return std::make_shared<REB>(jet);
    }
    case 4: { // RadioDetection 
        std::cout << "Введите коэффициент уменьшения маскировки (от 0.1 до 1): ";
        double radio_rate = getDouble(in, 0.1, 1);
        RadioDetection jet(health, health, speed, max_speed, max_guns, max_rockets, guns_cnt, rockets_cnt, weapons, Coordinates(x, y), detect_radius, radio_rate);
        return std::make_shared<RadioDetection>(jet);
    }
    case 5: { // Scout
        std::cout << "Введите коэффициент изменения процент попаданий пушки (от 0.1 до 1): ";
        double hit_chance_rate = getDouble(in, 0.1, 1);
        std::cout << "Введите коэффициент коэффициент уменьшения обнаружения (от 0.1 до 1): ";
        double detection_radius_decrease_rate = getDouble(in, 0.1, 1);
        std::cout << "Введите коэффициент уменьшения маскировки (от 0.1 до 1): ";
        double radio_rate = getDouble(in, 0.1, 1);
        Scout jet(health, health, speed, max_speed, max_guns, max_rockets, guns_cnt, rockets_cnt, weapons, Coordinates(x, y), detect_radius, hit_chance_rate, detection_radius_decrease_rate, radio_rate);
        return std::make_shared<Scout>(jet);
    }
    }

}

std::shared_ptr<Weapon> Dialog::createWeapon(std::istream& in, WeaponType w_type) {
    size_t damage = 0, distance = 0, speed = 0;
    std::cout << "Введите количество урона: ";
    damage = (w_type == WeaponType::Gun) ? static_cast<size_t>(getInt(in, 10, 300)) : static_cast<size_t>(getInt(in, 400, 1000));
    std::cout << "Введите дистанцию стрельбы: ";
    distance = (w_type == WeaponType::Gun) ? static_cast<size_t>(getInt(in, 10, 500)) : static_cast<size_t>(getInt(in, 50, 1000));
    std::cout << "Введите скорость стрельбы: ";
    speed = (w_type == WeaponType::Gun) ? static_cast<size_t>(getInt(in, 1, 15)) : static_cast<size_t>(getInt(in, 1, 3));
    
    if (w_type == WeaponType::Gun) {
        std::cout << "Введите вероятность попадания пушки: ";
        double hit_chance = getDouble(in, 0.1, 1);
        Gun res(damage, hit_chance, distance, speed);
        return std::make_shared<Gun>(res);
    }
    else {
        std::cout << "Введите количество ракет: ";
        size_t ammo = static_cast<size_t>(getInt(in, 1, 100));
        RocketLauncher res(damage, distance, speed, ammo);
        return std::make_shared<RocketLauncher>(res);
    }
}


void Dialog::moveUnits(Mission &mission, std::istream& in) {
    auto &team = mission.getTeam(Team::First);
    for (const auto& [name, unit] : team) {
        std::cout << "Звено " << name << std::endl;
        if (unit->getEnemyTarget() != nullptr) {
            std::cout << "Звено занято!\n";
            continue;
        }
        
        std::cout << "Приказы звену:\n";
        std::cout << "\t1) Оставаться на месте\n";
        std::cout << "\t2) Перемещение на новые координаты\n";

        std::cout << "Введите приказ: ";
        int order = getInt(in, 1, 2);
        switch (order)
        {
        case 1:
            unit->stay();
            break;
        case 2:
            std::cout << "Введите новые координаты (x, y): ";
            double new_x = getDouble(in);
            double new_y = getDouble(in);
            unit->move(Coordinates(new_x, new_y));
            break;
        }
    }
}