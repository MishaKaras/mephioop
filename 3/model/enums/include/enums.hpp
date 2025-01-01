#ifndef ENUMS_HPP
#define ENUMS_HPP
#include <cmath>
#include <random>
namespace Model {
    #define EPSYLON 0.000000001
    enum class JetType {
        Mask = 1, 
        PRO, 
        REB, 
        RadioDetection, 
        Scout,
        Empty
    };

    enum class WeaponType {
        Gun = 1, 
        RocketLauncher,
        Empty
    };

    enum class Team {
        First = 1,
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

        bool operator==(const Coordinates other) const {
            return x == other.x && y == other.y;
        }

        bool operator!=(const Coordinates other) const {
            return x != other.x || y != other.y;
        }
    };

    enum class Shape {
        Column,
        Line,
        Square
    };
}
#endif