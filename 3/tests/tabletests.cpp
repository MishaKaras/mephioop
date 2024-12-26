#define CATCH_CONFIG_MAIN
#include <catch2/catch.hpp>
#include "../model/table/include/table.hpp"
using namespace Model;

TEST_CASE("Table") {
    Table<std::string, int> table;
    
    SECTION("Adding elements to the table") {
        REQUIRE(table.size() == 0);
        REQUIRE(table.empty());

        table.add("Alpha", 10);
        std::cout << "added Alpha\n"; 
        table.add("Bravo", 20);
        std::cout << "added Bravo\n";

        REQUIRE(table.size() == 2);
        REQUIRE(!table.empty());
        REQUIRE_THROWS(table.add("Alpha", 15));
    }

    SECTION("Finding elements in the table") {
        table.add("Alpha", 10);
        table.add("Bravo", 20);

        REQUIRE(table.find("Alpha")->second == 10);
        REQUIRE(table.find("Bravo")->second == 20);

        REQUIRE_THROWS_AS(table.find("Charlie"), std::runtime_error);
    }

    SECTION("Checking existence of keys") {
        table.add("Alpha", 10);
        REQUIRE(table.contains("Alpha") == true);
        REQUIRE(table.contains("Bravo") == false);
    }

    SECTION("Removing elements from the table") {
        table.add("Alpha", 10);
        table.add("Bravo", 20);

        table.remove("Alpha");
        REQUIRE(!table.contains("Alpha"));
        REQUIRE(table.contains("Bravo"));
        REQUIRE(table.size() == 1);

        table.remove("Bravo");
        REQUIRE(table.empty());

        REQUIRE_THROWS_AS(table.remove("Charlie"), std::runtime_error);
    }

    SECTION("Clearing the table") {
        table.add("Alpha", 10);
        table.add("Bravo", 20);

        table.clear();
        REQUIRE(table.empty());
        REQUIRE(table.size() == 0);
    }
}
