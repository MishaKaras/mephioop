#ifndef ENUMS_HPP
#define ENUMS_HPP
#include <cmath>
namespace Model {
    #define EPSYLON 0.000000001
    enum class JetType {
        Mask, 
        PRO, 
        REB, 
        RadioDetection, 
        Scout
    };

    enum class WeaponType {
        Gun, 
        RocketLauncher
    };

    enum class Team {
        First,
        Second
    };

    struct Coordinates {
        double x;
        double y;
        Coordinates(double x, double y) {
            this->x = x;
            this->y = y;
        }
        Coordinates() : x(0), y(0) {}

        double distance(const Coordinates &other_coords) const {
            return std::sqrt(std::pow(x - other_coords.x, 2) + std::pow(y - other_coords.y, 2));
        }
    };

    enum class Shape {
        Column,
        Rhomb,
        Line,
        Square
    };
}
#endif