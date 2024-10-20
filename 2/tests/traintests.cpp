#define CATCH_CONFIG_MAIN

#include <catch2/catch.hpp>
#include "../src/train.hpp"
#include "../src/list.hpp"
#include <sstream>
#include <string>

using namespace Prog2;


TEST_CASE("Constructors") {
    SECTION("Default") {
        Train t;
        REQUIRE(t.getMax_mass() == 1000);
        REQUIRE(t.getMax_volume() == 100);
    }
    SECTION("1 container") {
        Container c;
        Train t(c);
        REQUIRE(t.getTrainSize() == 1);
    }
    SECTION("Max Mass and Volume") {
        Train train(2000, 200);
        REQUIRE(train.getMax_mass() == 2000);
        REQUIRE(train.getMax_volume() == 200);
    }
    SECTION("Move Constructor") {
        Container c(100, 10);
        Train train1(c);
        Train train2(std::move(train1));
        
        REQUIRE(train2.getTrainSize() == 1);
        REQUIRE(train1.getTrainSize() == 0);
    }
    SECTION("Copy Constructor") {
        Container c(10, 100);
        Train t1(c);
        Train t2(t1);
        
        REQUIRE(t2.getMax_mass() == t1.getMax_mass());
        REQUIRE(t2.getTrainSize() == t1.getTrainSize());
    }
    
}
TEST_CASE("Add Container") {
    Train train;
    Container container1(100, 10);
    Container container2(200, 20);
    
    train += container1;
    REQUIRE(train.getTrainSize() == 1);
    
    train += container2;
    REQUIRE(train.getTrainSize() == 2);

    Train t1(150, 100);
    Container c1(100, 10);
    Container c2(100, 10);
    
    t1 += c1;
    REQUIRE(t1.getTrainSize() == 1);
    REQUIRE_THROWS(t1 += c2);

    Train t2(1000, 10);
    Container c3(100, 20); 
    REQUIRE_THROWS(t2 += c3);
}
TEST_CASE("SumMass") {
    Train t;
    Container c1(100, 10);
    Container c2(200, 20);
    t += c1;
    t += c2;
    REQUIRE(t.sum_mass() == 300);
}
TEST_CASE("Delete Container") {
    Train t;
    Container c1(100, 10);
    Container c2(200, 20);
    t += c1;
    t += c2;
    t.delete_container(0); 
    REQUIRE(t.getTrainSize() == 1);
    REQUIRE(t.sum_mass() == 200);
    REQUIRE_THROWS(t.delete_container(10)); 
}
TEST_CASE("Mass center") {
    Train t;
    Container c1(200, 10);
    Container c2(200, 20);
    t += c1;
    t += c2;
    REQUIRE(t.m_center() == 1.5);
}
TEST_CASE("Minimize") {
    Train t;
    Container c1(100, 10);
    Container c2("a", 10, 50, Categories::Bulk);
    Container c3("b", 10, 50, Categories::Single);
    Container c4("a", 5, 5, Categories::Liquid);
    Container c5(100, 10);
    Container c6("d", 1, 1, Categories::Single);
    t += c1;
    t += c2;
    t += c3;
    t += c4;
    t += c5;
    t += c6;
    t.minimize();
    REQUIRE(t.getTrainSize() < 6);
    Train t1;
    t1 += c4;
    t1 += c1;
    t1.minimize();
    REQUIRE(t1.getTrainSize() == 2);
}
TEST_CASE("Safety") {
    Train t;
    Container c1(100, 10);
    Container c2("a", 10, 50, Categories::Bulk);
    Container c3(100, 10);
    t += c1;
    t += c2;
    t += c3;
    t.safety();
    REQUIRE(t.getTrainSize() == 4);
    REQUIRE(t[2].getCategory() == Categories::Empty);
    Train t2;
    Container c4("c", 10, 50, Categories::Bulk);
    Container c5("a", 10, 50, Categories::Bulk);
    Container c6("a", 10, 50, Categories::Bulk);
    t2 += c2;
    t2 += c1;
    t2 += c3;
    t2 += c4;
    t2 += c5;
    t2 += c6;

    t2.safety();
    
    REQUIRE(t2.getTrainSize() == 6);
    REQUIRE(t2[2].getName() == "c");

    Train t3;
    t3 += c1;
    t3 += c2;
    t3 += c4;
    t3 += c5;
    t3 += c6;
    t3 += c3;
    Container c7("a", 10, 50, Categories::Bulk);
    t3 += c7;
    t3.safety();
    REQUIRE(t3[3].getName() == "Unidentified");
}
TEST_CASE("Opertors") {
    SECTION("[]") {
        Train t;
        Container c1(100, 10);
        Container c2("a", 10, 50, Categories::Bulk);
        Container c3("b", 10, 50, Categories::Bulk);
        t += c1;
        t += c2;
        t += c3;
        REQUIRE_THROWS(t[10]);
    }
    SECTION("Copy =") {
        Train t1(500, 250);
        Container c1("a", 1, 1, Categories::Bulk);
        t1 += c1;
        Train t2;
        t2 = t1;
        REQUIRE(t2.getMax_mass() == 500);
    }
    SECTION("Move =") {
        Train t1(500, 250);
        Container c1("a", 1, 1, Categories::Bulk);
        t1 += c1;
        Train t2;
        t2 = std::move(t1);
        REQUIRE(t2.getMax_mass() == 500);
        REQUIRE(t1.getMax_mass() == 0);
    }
    SECTION(">>") {
        std::string str = "1230\n123\n1\nabc\n0\n0\nEmpty\n";
        std::istringstream iss(str);
        Train t1;
        iss >> t1;
        REQUIRE(t1.getMax_mass() == 1230);
    }
    SECTION("<<") {
        std::stringstream os;
        Train t1(1234, 123);
        Container c1("a", 100, 10, Categories::Bulk);
        t1 += c1;
        os << t1;
        std::ostringstream oss;
        oss << os.rdbuf();
        REQUIRE(oss.str() == "1234\n123\n1\nName: a\nMass: 100\nVolume: 10\nCategory: Bulk\n");
        os.str("");
        oss.str("");
    }
}
