#define CATCH_CONFIG_MAIN

#include <catch2/catch.hpp>
#include "../src/container.hpp"

using namespace Prog2;

TEST_CASE("ContainerConstructor") {
    SECTION("Default") {
        Container c1;
        REQUIRE(c1.getCategory() == Categories::Empty);
        REQUIRE(c1.getMass() == 0);
        REQUIRE(c1.getName() == "Unidentified");
        REQUIRE(c1.getVolume() == 0);
    }
    SECTION("Full-fielded") {
        Container c2("c2", 1.5, 3.75, Categories::Liquid);
        REQUIRE(c2.getCategory() == Categories::Liquid);
        REQUIRE(c2.getMass() == 1.5);
        REQUIRE(c2.getName() == "c2");
        REQUIRE(c2.getVolume() == 3.75);

        REQUIRE_THROWS(Container("", 1.5, 3.75, Categories::Liquid));
        REQUIRE_THROWS(Container("abc", -1.5, 3.75, Categories::Liquid));
        REQUIRE_THROWS(Container("abc", 1.5, -3.75, Categories::Liquid));
        REQUIRE_THROWS(Container("abc", 0, 3.75, Categories::Liquid));
    }
    SECTION("Mass-Volume") {
        Container c(1.5, 3.75);
        REQUIRE(c.getCategory() == Categories::Dangerous);
        REQUIRE(c.getMass() == 1.5);
        REQUIRE(c.getName() == "Unidentified");
        REQUIRE(c.getVolume() == 3.75);
    
        REQUIRE_THROWS(Container(0, 3.7));
        REQUIRE_THROWS(Container(1.1, 0));
        REQUIRE_THROWS(Container(15.4, -30));
        REQUIRE_THROWS(Container(-10, 3.7));
    }
}

TEST_CASE("ContainerMethods", "Setters") {
    SECTION("Setters") {
        Container c;
        c.setName("Name");
        REQUIRE(c.getName() == "Name");
        REQUIRE_THROWS(c.setName(""));

        c.setCategory(Categories::Liquid);
        REQUIRE(c.getCategory() == Categories::Liquid);
        c.setCategory(Categories::Empty);
        REQUIRE(c.getCategory() == Categories::Empty);
        REQUIRE(c.getMass() == 0);      // Проверим сравнение double
        REQUIRE(c.getVolume() < EPSILON);

        c.setMass(13.3);
        REQUIRE(c.getMass() == 13.3);
        REQUIRE_THROWS(c.setMass(-125));

        c.setVolume(4.5);
        REQUIRE(c.getVolume() == 4.5);
        REQUIRE_THROWS(c.setVolume(-35));
    }

    SECTION("Methods") {
        SECTION("Overload") {
            Container c1("a", 5, 1.5, Categories::Liquid);
            Container cto("a", 3, 8, Categories::Gas);
            REQUIRE_THROWS(c1.overload(cto, 10));
            c1.overload(cto, 5); // Moving to the >> overload
            REQUIRE(c1.getMass() == 0);
            REQUIRE(c1.getVolume() == 0);
            REQUIRE(cto.getVolume() == 9.5);
            REQUIRE(cto.getMass() == 8);
            REQUIRE(cto.getCategory() == Categories::Liquid);
        }
    }
}