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
// TEST_CASE("Safety") {
//     Train t;
//     Container c1(100, 10);
//     Container c2("a", 10, 50, Categories::Bulk);
//     Container c3(100, 10);
//     t += c1;
//     t += c2;
//     t += c3;
//     t.safety();
//     REQUIRE(t.getTrainSize() == 4);
//     Train t2;
//     Container c4("c", 10, 50, Categories::Bulk);
//     Container c5("a", 10, 50, Categories::Bulk);
//     Container c6("a", 10, 50, Categories::Bulk);
//     t2 += c1;
//     t2 += c2;
//     t2 += c3;
//     t2 += c4;
//     t2 += c5;
//     t2 += c6;
//     t2.safety();
//     REQUIRE(t2.getTrainSize() == 6);
//     //std::cout << t2[2].getName() << std::endl;
//     REQUIRE(t2[2].getName() == "c");
// }
TEST_CASE("Copy operator =") {
    Train t1(500, 20);
    Container c1(100, 10);
    t1 += c1;
    
    Train t2;
    t2 = t1;
    REQUIRE(t2.getMax_mass() == 500);
    REQUIRE(t2.getTrainSize() == 1);
}
TEST_CASE("Move operator =") {
    Train t1(500, 20);
    Container c1(100, 10);
    t1 += c1;
    
    Train t2;
    t2 = std::move(t1);
    REQUIRE(t2.getMax_mass() == 500);
    REQUIRE(t2.getTrainSize() == 1);
    REQUIRE(t1.getTrainSize() == 0);
}