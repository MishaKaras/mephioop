#define CATCH_CONFIG_MAIN
#include <catch2/catch.hpp>
// #include "../model/Jet/include/jet.hpp"
// #include "../model/unit/include/unit.hpp"
// #include "../model/jet_types/Mask/include/mask.hpp"

#include <jet.hpp>
#include <unit.hpp>
#include <mask.hpp>
#include <rlauncher.hpp>
#include <gun.hpp>

using namespace Model;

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
}

// TEST_CASE("Unit: Combat behavior", "[Unit]") {
//     auto friendlyJet = std::make_shared<Jet>(Coordinates(0, 0), 300);
//     auto enemyJet = std::make_shared<Jet>(Coordinates(100, 0), 300);
//     enemyJet->setHealth(100);
//     Unit friendlyUnit(Coordinates(0, 0), Shape::Line, {friendlyJet});
//     Unit enemyUnit(Coordinates(100, 0), Shape::Line, {enemyJet});

//     SECTION("Unit attacks enemy unit") {
//         friendlyUnit.attack_unit(std::make_shared<Unit>(enemyUnit));
//         REQUIRE(enemyJet->getHealth() < 100); // Проверяем, что враг получил урон
//     }

//     SECTION("Unit doesn't attack if enemy is destroyed") {
//         enemyJet->destroy();
//         friendlyUnit.attack_unit(std::make_shared<Unit>(enemyUnit));
//         REQUIRE(enemyJet->getHealth() == 0);
//     }

//     SECTION("Throws exception if enemy unit is null") {
//         REQUIRE_THROWS_AS(friendlyUnit.attack_unit(nullptr), std::invalid_argument);
//     }
// }

// TEST_CASE("Unit: Utility methods", "[Unit]") {
//     auto jet1 = std::make_shared<Mask>();
//     auto jet2 = std::make_shared<Mask>();
//     Unit unit(Coordinates(0, 0), Shape::Line, {jet1, jet2});

//     SECTION("Calculate speed correctly") {
//         jet1->setSpeed(300);
//         jet2->setSpeed(250);
//         REQUIRE(unit.getSpeed() == 250); // Минимальная скорость
//     }
// }