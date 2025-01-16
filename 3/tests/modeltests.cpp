#define CATCH_CONFIG_MAIN
#include <catch2/catch.hpp>

#include <table.hpp>
#include <mission.hpp>
#include <jet.hpp>
#include <unit.hpp>
#include <mask.hpp>
#include <pro.hpp>
#include <radiodetection.hpp>
#include <reb.hpp>
#include <scout.hpp>
#include <rlauncher.hpp>
#include <gun.hpp>

using namespace Model;

//
// ТЕСТЫ Миссии
//

TEST_CASE("Mission: Constructors", "[Mission]") {
    SECTION("Default constructor initializes empty mission") {
        Mission mission;

        REQUIRE(mission.getTeam(Team::First).size() == 0);
        REQUIRE(mission.getRebs(Team::First).size() == 0);
    }

    SECTION("Constructor with initialization") {
        Table<std::string, std::shared_ptr<Unit>> first_team;
        Table<std::string, std::shared_ptr<Unit>> second_team;
        
        auto j1 = std::make_shared<Mask>();
        auto j2 = std::make_shared<REB>();


        Unit unit1(Coordinates(0, 0), Shape::Line, {j1});
        Unit unit2(Coordinates(0, 0), Shape::Line, {j2});

        first_team.add("Alpha", std::make_shared<Unit>(unit1));
        second_team.add("Beta", std::make_shared<Unit>(unit2));

        Mission mission(first_team, second_team);

        REQUIRE(mission.getTeam(Team::First).size() == 1);
        REQUIRE(mission.getTeam(Team::Second).size() == 1);
        REQUIRE(mission.getRebs(Team::Second).size() == 1);
    }
}

TEST_CASE("Mission: Add and delete units", "[Mission]") {
    Mission mission;

    auto j1 = std::make_shared<Mask>();
    auto j2 = std::make_shared<REB>();
    Unit unit1(Coordinates(0, 0), Shape::Line, {j1});
    Unit unit2(Coordinates(0, 0), Shape::Line, {j2});

    SECTION("Add units to teams") {
        mission.addUnit(Team::First, "Alpha", std::make_shared<Unit>(unit1));
        mission.addUnit(Team::Second, "Beta", std::make_shared<Unit>(unit2));

        REQUIRE_THROWS(mission.addUnit(Team::First, "a", nullptr));
        REQUIRE(mission.getTeam(Team::First).size() == 1);
        REQUIRE(mission.getTeam(Team::Second).size() == 1);
        REQUIRE(mission.getRebs(Team::Second).size() == 1);
        REQUIRE_THROWS(mission.addUnit(Team::First, "Alpha", std::make_shared<Unit>(unit1)));
    }

    SECTION("Delete existing unit") {
        mission.addUnit(Team::First, "Alpha", std::make_shared<Unit>(unit2));
        REQUIRE_THROWS(mission.deleteUnit(Team::First, "g"));
        mission.deleteUnit(Team::First, "Alpha");
        REQUIRE(mission.getTeam(Team::First).size() == 0);
        REQUIRE(mission.getRebs(Team::First).size() == 0);
    }

    SECTION("Delete non-existent unit throws exception") {
        REQUIRE_THROWS(mission.deleteUnit(Team::First, "NonExistent"));
    }
}

TEST_CASE("Mission: Add and delete jets", "[Mission]") {
    Mission mission;
    auto j1 = std::make_shared<Mask>();
    Unit unit(Coordinates(0, 0), Shape::Line, {j1});
    mission.addUnit(Team::First, "Alpha", std::make_shared<Unit>(unit));

    //auto gun = std::make_shared<Gun>(0.7);
    auto j2 = std::make_shared<REB>();

    SECTION("Add jet to existing unit") {
        mission.addJet(Team::First, j2, "Alpha");

        REQUIRE(mission.getTeam(Team::First).size() == 1);
        REQUIRE(mission.getRebs(Team::First).size() == 1);
    }

    SECTION("Add jet to new unit") {
        mission.addJet(Team::First, j2, "Beta");

        REQUIRE(mission.getTeam(Team::First).size() == 2);
        REQUIRE(mission.getRebs(Team::First).size() == 1);
    }

    SECTION("Delete jet from unit") {
        mission.addJet(Team::First, j2, "Alpha");
        REQUIRE(mission.getTeam(Team::First).find("Alpha")->second->getJetsCount() == 2);
        mission.deleteJet(Team::First, "Alpha", j2);

        REQUIRE(mission.getTeam(Team::First).find("Alpha")->second->getJetsCount() == 1);
        //REQUIRE(unit.getJetsCount() == 1);
        REQUIRE(mission.getRebs(Team::First).size() == 0);
    }
}

TEST_CASE("Mission: Update and debuffs", "[Mission]") {
    Mission mission;
    auto g1 = std::make_shared<Gun>(0.7);
    auto reb1 = std::make_shared<REB>();
    auto reb2 = std::make_shared<REB>();
    reb1->setCoordinates(0, 0);
    reb1->setRebRate(0.5);
    reb2->setCoordinates(500, 0);
    reb2->setRebRate(0.7);
    reb2->setDetectionRadius(10000);
    auto unit1 = std::make_shared<Unit>(Coordinates(0, 0), Shape::Line, std::list<std::shared_ptr<Jet>>{reb1});
    auto unit2 = std::make_shared<Unit>(Coordinates(10, 10), Shape::Line, std::list<std::shared_ptr<Jet>>{reb2});

    mission.addUnit(Team::First, "Alpha", unit1);
    mission.addUnit(Team::Second, "Beta", unit2);

    SECTION("Update debuffs based on REB proximity") {
        mission.updateDebuffs(Team::First);

        REQUIRE(reb1->getDebuff() < 1.0);  // Уменьшение дебаффа
    }

    SECTION("Remove dead jets from units") {
        reb1->setHealth(0);
        mission.removeDeadJets(Team::First);

        REQUIRE(mission.getTeam(Team::First).find("Alpha") == mission.getTeam(Team::First).end());
        REQUIRE(mission.getRebs(Team::First).size() == 0);
    }
}

TEST_CASE("Mission: Set targets", "[Mission]") {
    Mission mission;
    auto j1 = std::make_shared<PRO>();
    auto j2 = std::make_shared<Scout>();
    j1->setDetectionRadius(1000);
    j2->setDetectionRadius(1000);
    auto unit1 = std::make_shared<Unit>(Coordinates(0, 0), Shape::Line, std::list<std::shared_ptr<Jet>>{j1});
    auto unit2 = std::make_shared<Unit>(Coordinates(500, 0), Shape::Line, std::list<std::shared_ptr<Jet>>{j2});

    mission.addUnit(Team::First, "Alpha", unit1);
    mission.addUnit(Team::Second, "Beta", unit2);

    SECTION("Set target for units") {
        mission.setTargets(Team::First);
        REQUIRE(unit1->getEnemyTarget() == unit2);
        
        j2->setDetectionRadius(10);
        std::cout << "New detection radius: " << unit2->getDetectionRadius() << std::endl;
        mission.setTargets(Team::Second);
        REQUIRE(unit2->getEnemyTarget() == nullptr);
    }

    auto j3 = std::make_shared<REB>();
    auto unit3 = std::make_shared<Unit>(Coordinates(100, 0), Shape::Line, std::list<std::shared_ptr<Jet>>{j3});
    mission.addUnit(Team::Second, "Gamma", unit3);

    SECTION("Mission: find closest target", "[Mission]") {
        mission.setTargets(Team::First);
        REQUIRE(unit1->getEnemyTarget() == unit3);
    } 
}

TEST_CASE("Mission: Update mission", "[Mission]") {
    Mission mission;
    auto reb1 = std::make_shared<REB>();
    auto reb2 = std::make_shared<REB>();
    reb2->setCoordinates(250, 250);
    reb1->setSpeed(50);
    auto dead1 = std::make_shared<Mask>();
    dead1->setHealth(0);
    auto unit1 = std::make_shared<Unit>(Coordinates(0, 0), Shape::Line, std::list<std::shared_ptr<Jet>>{reb1, dead1});
    auto unit2 = std::make_shared<Unit>(Coordinates(50, 50), Shape::Line, std::list<std::shared_ptr<Jet>>{reb2});

    mission.addUnit(Team::First, "Alpha", unit1);
    mission.addUnit(Team::Second, "Beta", unit2);

    auto unit3 = std::make_shared<Unit>(Coordinates(100, 100), Shape::Line, std::list<std::shared_ptr<Jet>>{dead1});
    mission.addUnit(Team::Second, "Gamma", unit3);

    SECTION("Update mission state") {
        mission.update(1.0);
        
        REQUIRE(unit1->getJetsCount() == 1); // Удалился мертвый самолет из Unit1
        auto team2 = mission.getTeam(Team::Second);
        REQUIRE(team2.size() == 1); // Удалилось мертвое звено из Team::Second

        std::cout << "reb1 debuff: " << reb1->getDebuff() << std::endl;
        std::cout << "reb2 debuff: " << reb2->getDebuff() << std::endl;

        REQUIRE(reb1->getDebuff() < 1); // Произошел updateDebuffs
        REQUIRE(reb2->getDebuff() < 1);

        REQUIRE(unit1->getEnemyTarget() == unit2);  // Назначились цели для атаки
        REQUIRE(unit2->getEnemyTarget() == unit1);

        REQUIRE(unit1->getTargetCoordinates() != unit1->getCoordinates());  // Звено Team::First должно двигаться
        REQUIRE(unit2->getTargetCoordinates() == unit2->getCoordinates()); // Звено Team::Second осталось на месте


        REQUIRE(unit1->getCoordinates().x > 0); // Unit1 двигается к противнику
        
    }
}






//
// ТЕСТЫ Самолетов
//

TEST_CASE("Jet basic") {
    Mask jet1{};
    SECTION("Setters") {
        jet1.setHealth(20);
        REQUIRE(jet1.getHealth() == 20);
        REQUIRE_THROWS(jet1.setSpeed(-500));
        REQUIRE_THROWS(jet1.setDebuff(1.1));
        jet1.setDebuff(0.5);
        REQUIRE(jet1.getDebuff() == 0.5);
    }

    SECTION("Add weapon") {
        REQUIRE_THROWS(jet1.addWeapon(nullptr));

        auto g1 = std::make_shared<Gun>(100, 0.5, 300, 50);
        REQUIRE(g1->getType() == WeaponType::Gun);
        jet1.addWeapon(g1);
        REQUIRE(jet1.getGunsAmount() == 1);
        for (size_t i = 0; i < 3; i++)
        {
            auto g2 = std::make_shared<Gun>(100, 0.5, 300, 50);
            jet1.addWeapon(g2);
        }
        auto g3 = std::make_shared<Gun>(100, 0.5, 300, 50);
        REQUIRE_THROWS(jet1.addWeapon(g3));

        auto r1 = std::make_shared<RocketLauncher>(1000, 3000, 2, 10);
        jet1.addWeapon(r1);
        REQUIRE(jet1.getRocketLaunchersAmount() == 1);
        auto r2 = std::make_shared<RocketLauncher>(1000, 3000, 2, 10);
        jet1.addWeapon(r2);
        auto r3 = std::make_shared<RocketLauncher>(1000, 3000, 2, 10);
        REQUIRE_THROWS(jet1.addWeapon(r3));
    }

    SECTION("Attack radius") {
        auto g1 = std::make_shared<Gun>(100, 0.5, 300, 50);
        auto g2 = std::make_shared<Gun>(100, 0.5, 100, 50);
        auto g3 = std::make_shared<Gun>(100, 0.5, 200, 50);
        jet1.addWeapon(g3);
        jet1.addWeapon(g1);
        jet1.addWeapon(g2);
        REQUIRE(jet1.attackRadius() == 300);
    }

    SECTION("Shoot") {
        RadioDetection attack_jet;
        auto defence_jet = std::make_shared<RadioDetection>();
        auto g1 = std::make_shared<Gun>(100, 0.7, 300, 10); // Damage, chance, dist, speed
        auto g2 = std::make_shared<Gun>(100, 0.6, 100, 5);
        auto g3 = std::make_shared<Gun>(100, 0.5, 200, 8);

        auto r1 = std::make_shared<RocketLauncher>(1000, 3000, 1, 2); // Damage, dist, speed, ammo
        attack_jet.addWeapon(g1);
        attack_jet.addWeapon(g2);
        attack_jet.addWeapon(g3);
        attack_jet.addWeapon(r1);
        attack_jet.setCoordinates(100, 100);
        defence_jet->setCoordinates(110, 110);

        attack_jet.shoot(defence_jet);
        REQUIRE(defence_jet->getHealth() <= defence_jet->getMaxHealth());
        // int shoots = 0;
        // while (defence_jet->isDestroyed() == false)
        // {
        //     attack_jet.shoot(defence_jet);
        //     ++shoots;
        // }
        // REQUIRE(defence_jet->getHealth() == 0);
        // std::cout << "Shoots " << shoots << std::endl;

        defence_jet->setHealth(1000);
        defence_jet->setCoordinates(5000, 5000);
        attack_jet.shoot(defence_jet);
        REQUIRE(defence_jet->getHealth() == 1000);

        auto defence_jet_2 = std::make_shared<PRO>();
        auto r2 = std::make_shared<RocketLauncher>(1000, 3000, 1, 10);
        attack_jet.addWeapon(r2);
        defence_jet_2->setCoordinates(110, 110);
        defence_jet_2->setProProbability(1);
        while (defence_jet_2->getCurrentCharges() == defence_jet_2->getMaxCharges())
            attack_jet.shoot(defence_jet_2);
        REQUIRE(defence_jet_2->getHealth() > 9000);
    }

    SECTION ("Constructor") {
        std::vector<std::shared_ptr<Weapon>> weapons;
        PRO jet(1000, 1000, 100, 100, 10, 2, 0, 0, weapons, Coordinates(0, 0), 1000, 10, 10, 0.9);
        REQUIRE(jet.getProbability() == 0.9);
        REQUIRE(jet.getCurrentCharges() == 10);
        REQUIRE(jet.getMaxCharges() == 10);
        REQUIRE(jet.getDebuff() == 1);
        REQUIRE_THROWS(jet.setProProbability(1.1));

        PRO jet2(jet);
        REQUIRE(jet2.getHealth() == 1000);
        REQUIRE_NOTHROW(jet2 = jet);
    }
}

TEST_CASE("Jet abilities") {
    Mask mask;
    REQUIRE(mask.maskRate() == 0.7);
    REQUIRE(mask.gunMissProbability() == 0.7);
    REQUIRE(mask.usePRO() == false);
    REQUIRE(mask.proProbability() == 0);
    REQUIRE(mask.enemyRadioDecrease() == 1);

    REB reb;
    REQUIRE(reb.maskRate() == 1);
    REQUIRE(reb.gunMissProbability() == 1);
    REQUIRE(reb.usePRO() == false);
    REQUIRE(reb.proProbability() == 0);
    REQUIRE(reb.enemyRadioDecrease() == 0.7);

    Scout scout;
    REQUIRE(scout.maskRate() == 0.7);
    REQUIRE(scout.enemyMaskDecrease() == 0.7);
    REQUIRE(scout.gunMissProbability() == 0.7);
    REQUIRE(scout.usePRO() == false);
    REQUIRE(scout.proProbability() == 0);
    REQUIRE(scout.enemyRadioDecrease() == 1);
}






//
// ТЕСТЫ КЛАССА WEAPON
//

TEST_CASE("Weapon class initialization") {

    SECTION("Parameterized constructor initializes with given values") {
        Gun weapon(20, 0.7, 1000, 10); // damage, chance, dist, speed
        REQUIRE(weapon.getDamage() == 20);
        REQUIRE(weapon.getDistance() == 1000);
        REQUIRE(weapon.getFireSpeed() == 10);
        REQUIRE(weapon.getType() == WeaponType::Gun);

        Gun w2(0.5);
        REQUIRE(w2.getDamage() == 10);
        REQUIRE(w2.getType() == WeaponType::Gun);
    }

    SECTION("Invalid parameters throw exception") {
        REQUIRE_THROWS_AS(Gun(100, 300, 1000, 10), std::invalid_argument);
    }
}

TEST_CASE("RocketLauncher class functionality") {
    RocketLauncher launcher(30, 400, 3, 5); // damage, dist, speed, ammo
    SECTION("Initial ammo count is correct") {
        REQUIRE(launcher.getCurrentAmmo() == 5);
        REQUIRE(launcher.getMaxAmmo() == 5);
    }

    SECTION("Shooting decreases ammo") {
        launcher.shoot(0.9);
        REQUIRE(launcher.getCurrentAmmo() == 4);
    }

    SECTION("Shooting when empty") {
        launcher = RocketLauncher(30, 400, 3, 0); // Set ammo to 0
        REQUIRE(launcher.isEmpty() == true);
        REQUIRE(launcher.shoot(0.1) == false); // Should not shoot
    }

    SECTION("Hit chance is calculated correctly") {
        double miss_probability_rate = 1; // 20% miss chance
        REQUIRE(launcher.shoot(miss_probability_rate) == false);
        miss_probability_rate = 0;
        REQUIRE(launcher.shoot(miss_probability_rate) == true);
    }
}

TEST_CASE("Gun class functionality") {
    Gun gun(25, 1, 300, 2); // damage, chance, dist, speed

    SECTION("Hit chance is set correctly") {
        REQUIRE(gun.getHitChance() == 1);
    }

    SECTION("Shooting with valid hit chance") {
        REQUIRE(gun.shoot(1) == true);
        REQUIRE(gun.shoot(0) == false);
    }

    SECTION("Invalid hit chance throws exception") {
        REQUIRE_THROWS_AS(Gun(25, -0.1, 300, 2), std::invalid_argument);
        REQUIRE_THROWS_AS(Gun(25, 1.1, 300, 2), std::invalid_argument);
    }

    SECTION("Shooting does not change ammo count") {
        REQUIRE(gun.isEmpty() == false); // Gun is never empty in this implementation
    }
}

//
// ТЕСТЫ КЛАССА UNIT
//

TEST_CASE("Unit: Initialization", "[Unit]") {
    SECTION("Default constructor") {
        Unit unit;
        REQUIRE(unit.getCoordinates().x == 0);
        REQUIRE(unit.getCoordinates().y == 0);
        REQUIRE(unit.getEnemyTarget() == nullptr);
    }

    SECTION("Parameterized constructor") {
        auto jet = std::make_shared<Mask>();
        std::list<std::shared_ptr<Jet>> jets;
        jets.push_back(jet);
        Unit unit(Coordinates(10, 20), Shape::Line, jets);
        REQUIRE(unit.getCoordinates().x - 10 < EPSYLON);
        REQUIRE(unit.getCoordinates().y - 20 < EPSYLON);
        REQUIRE(unit.getShape() == Shape::Line);
        REQUIRE(unit.getJetsCount() == 1);
        REQUIRE(jet->getCoordinates().y == 20);
        REQUIRE(jet->getCoordinates().x == -20);

        REQUIRE_THROWS_AS(Unit(Coordinates(10, 20), Shape::Line, {}), std::invalid_argument);
    }
}

TEST_CASE("Unit: Adding and deleting jets", "[Unit]") {
    auto jet1 = std::make_shared<Mask>();
    auto jet2 = std::make_shared<Mask>();
    Unit unit(Coordinates(10, 10), Shape::Line, {jet1});
    //std::cout << "Jet1: x = " << jet1->getCoordinates().x << "y = " << jet1->getCoordinates().y << std::endl;
    SECTION("Add a new jet to the unit") {
        unit.addJet(jet2);
        REQUIRE(unit.getJetsCount() == 2);
        //std::cout << "Jet2: x = " << jet2->getCoordinates().x << "y = " << jet2->getCoordinates().y << std::endl;
        REQUIRE(jet2->getCoordinates().y != 0); // Проверяем, что координаты обновлены
    }

    SECTION("Throws exception if unit is full") {
        for (int i = 0; i < 3; ++i) {
            auto new_jet = std::make_shared<Mask>();
            unit.addJet(new_jet);
        }
        REQUIRE_THROWS_AS(unit.addJet(jet2), std::runtime_error);
    }

    Unit unit2(Coordinates(100, 100), Shape::Column, {jet1});
    SECTION("Add jet in column") {
        REQUIRE(jet1->getCoordinates().x == 100);
        REQUIRE(jet1->getCoordinates().y == 70);
    }

    Unit unit3(Coordinates(100, 100), Shape::Square, {jet1});
    SECTION("Add jet in square") {
        REQUIRE(jet1->getCoordinates().x == 80);
        REQUIRE(jet1->getCoordinates().y == 120);
    }

    SECTION("Delete a jet from the unit") {
        unit.deleteJet(jet1);
        REQUIRE(unit.getJetsCount() == 0);
    }
}

TEST_CASE("Unit: Update behavior", "[Unit]") {
    auto jet1 = std::make_shared<Mask>();
    jet1->setSpeed(20);
    Unit unit(Coordinates(0, 0), Shape::Line, {jet1});

    SECTION("Unit moves towards the target") {
        unit.move(Coordinates(1000, 0));
        REQUIRE(unit.getTargetCoordinates().x == 1000);
        unit.update(1.0);
        REQUIRE(unit.getCoordinates().x > 0);
        REQUIRE(unit.getCoordinates().x <= 300); // Не превышает скорость
    }

    SECTION("Unit stops if target is reached") {
        unit.move(Coordinates(0, 0));
        unit.update(1.0);
        REQUIRE(unit.getCoordinates().x == 0);
        REQUIRE(unit.getCoordinates().y == 0);
    }

    SECTION("Move") {
        unit.move(Coordinates(100, 100));
        REQUIRE(unit.getTargetCoordinates().x == 100);
        unit.stay();
        REQUIRE(unit.getTargetCoordinates().x == 0);
    }
}

TEST_CASE("Unit: Attack unit", "[Unit]") {
    std::vector<std::shared_ptr<Model::Weapon>> weapons;
    std::vector<std::shared_ptr<Model::Weapon>> weapons2;
    std::vector<std::shared_ptr<Model::Weapon>> weapons3;

    auto j1 = std::make_shared<Mask>(1000, 1000, 100, 300, 2, 1, 0, 0, weapons, Coordinates(0, 0), 1000, 0.8, 0.8);
    auto g1 = std::make_shared<Gun>(0.8);
    auto g2 = std::make_shared<Gun>(0.5);
    auto r1 = std::make_shared<RocketLauncher>();
    j1->addWeapon(g1);
    j1->addWeapon(g2);
    j1->addWeapon(r1); 
    Unit attacker(Coordinates(0, 0), Shape::Line, {j1});
    REQUIRE_THROWS(attacker.attack_unit(nullptr));

    auto e1 = std::make_shared<PRO>(500, 500, 100, 300, 1, 1, 0, 0, weapons2, Coordinates(100, 100), 300, 2, 2, 0.7);
    auto e2 = std::make_shared<RadioDetection>(1000, 1000, 50, 100, 5, 0, 0, 0, weapons3, Coordinates(50, 50), 500, 0.9);
    Unit defenser(Coordinates(100, 100), Shape::Column, {e1, e2});

    REQUIRE_NOTHROW(attacker.attack_unit(std::make_shared<Unit>(defenser)));
    bool isDamaged = e1->getHealth() < e1->getMaxHealth() || e2->getHealth() < e2->getMaxHealth();
    REQUIRE(isDamaged == true);
}

TEST_CASE("Unit: Utility methods", "[Unit]") {
    auto jet1 = std::make_shared<Mask>();
    auto jet2 = std::make_shared<Mask>();
    Unit unit(Coordinates(0, 0), Shape::Line, {jet1, jet2});

    SECTION("Calculate speed correctly") {
        jet1->setSpeed(100);
        jet2->setSpeed(70);
        REQUIRE(unit.getSpeed() == 70); // Минимальная скорость
    }

    SECTION("Getters") {
        auto jet3 = std::make_shared<PRO>();
        jet3->setHealth(0);
        unit.addJet(jet3);
        REQUIRE(unit.getJetsCount() == 3);
        REQUIRE(unit.getAliveJetsCount() == 2);
        jet1->setDetectionRadius(10);
        jet2->setDetectionRadius(50);
        jet3->setDetectionRadius(100);
        REQUIRE(unit.getDetectionRadius() == 100);
        REQUIRE(unit.getMaskRate() == 0.7);
    }
}