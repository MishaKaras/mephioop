#define CATCH_CONFIG_MAIN

#include <catch2/catch.hpp>
#include "../src/container.hpp"
#include <sstream>
#include <string>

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
            Container c11("a", 6, 1.5, Categories::Liquid);
            Container cto1("a", 3, 8, Categories::Gas);
            REQUIRE_THROWS(c11.overload(cto1, 10));
            c11.overload(cto1, 6); // Moving to the >> overload
            REQUIRE(c11.getMass() == 0);
            REQUIRE(c11.getVolume() == 0);
            REQUIRE(cto1.getVolume() == 9.5);
            REQUIRE(cto1.getMass() == 9);
            REQUIRE(cto1.getCategory() == Categories::Liquid);

            Container c1("a", 6, 1.5, Categories::Liquid);
            Container cto("a", 3, 8, Categories::Gas);
            c1.overload(cto, 2);
            REQUIRE(c1.getMass() == 4);
            REQUIRE(c1.getVolume() == 1);
            REQUIRE(cto.getVolume() == 8.5);
            REQUIRE(cto.getMass() == 5);
            REQUIRE(cto.getCategory() == Categories::Liquid);

            c1.setCategory(Categories::Dangerous);
            REQUIRE_THROWS(c1.overload(cto, 2));
            c1.setCategory(Categories::Single);
            REQUIRE_THROWS(c1.overload(cto, 2));
            c1.setCategory(Categories::Bulk);
            cto.setName("b");
            REQUIRE_THROWS(c1.overload(cto, 2));
        }

        SECTION("Output") {
            std::stringstream os;
            Container c("c1", 3.5, 5.1, Categories::Liquid);
            c.output(os);
            std::ostringstream oss;
            oss << os.rdbuf();
            REQUIRE(oss.str() == "Name: c1\nMass: 3.5\nVolume: 5.1\nCategory: Liquid\n");
            os.str("");
            oss.str("");

            c.setCategory(Categories::Bulk);
            c.output(os);
            oss << os.rdbuf();
            REQUIRE(oss.str() == "Name: c1\nMass: 3.5\nVolume: 5.1\nCategory: Bulk\n");
            os.str("");
            oss.str("");

            c.setCategory(Categories::Dangerous);
            c.output(os);
            oss << os.rdbuf();
            REQUIRE(oss.str() == "Name: c1\nMass: 3.5\nVolume: 5.1\nCategory: Dangerous\n");
            os.str("");
            oss.str("");

            c.setCategory(Categories::Single);
            c.output(os);
            oss << os.rdbuf();
            REQUIRE(oss.str() == "Name: c1\nMass: 3.5\nVolume: 5.1\nCategory: Single\n");
            os.str("");
            oss.str("");

            c.setCategory(Categories::Empty);
            c.output(os);
            oss << os.rdbuf();
            REQUIRE(oss.str() == "Name: c1\nMass: 0\nVolume: 0\nCategory: Empty\n");
            os.str("");
            oss.str("");

            Container c2("c2", 4.1, 6.2, Categories::Gas);
            os << c2;
            oss << os.rdbuf();
            REQUIRE(oss.str() == "Name: c2\nMass: 4.1\nVolume: 6.2\nCategory: Gas\n");
        }
        SECTION("Input") {
            std::string str_c = "abc\n0\n0\nEmpty\n";
            std::istringstream iss(str_c);
            Container c;
            iss >> c;
            REQUIRE(c.getName() == "abc");
            REQUIRE(c.getMass() == 0);
            REQUIRE(c.getVolume() == 0);
            REQUIRE(c.getCategory() == Categories::Empty);

            str_c = "abc\n1\n2\nLiquid\n";
            std::istringstream iss_2(str_c);
            iss_2 >> c;
            REQUIRE(c.getName() == "abc");
            REQUIRE(c.getMass() == 1);
            REQUIRE(c.getVolume() == 2);
            REQUIRE(c.getCategory() == Categories::Liquid);

            str_c = "abc\n1\n2\nFijosisgsdgsdg\n";
            std::istringstream iss_3(str_c);
            REQUIRE_THROWS(iss_3 >> c);

            str_c = "def\n1\n1\nLiquid\n";
            std::istringstream iss_4(str_c);
            Container c_1;
            c_1.input(iss_4);
            REQUIRE(c_1.getName() == "def");
            REQUIRE(c_1.getMass() == 1);
            REQUIRE(c_1.getVolume() == 1);
            REQUIRE(c_1.getCategory() == Categories::Liquid);
        }
        SECTION("AddMass") {
            Container c("c1", 1, 1, Categories::Liquid);
            c.addMass(3);
            REQUIRE(c.getMass() == 4);
            REQUIRE(c.getVolume() == 4);
            c.setVolume(0);
            REQUIRE_THROWS(c.addMass(1));
            c.addMass(2, 2);
            REQUIRE(c.getMass() == 6);
            REQUIRE(c.getVolume() == 2);
            c.setVolume(0);
            REQUIRE_THROWS(c.addMass(3));
        }
    }
}