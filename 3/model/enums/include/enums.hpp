#ifndef ENUMS_HPP
#define ENUMS_HPP
namespace Model {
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

    struct Coordinate {
        double x;
        double y;
    };

    enum class Shape {
        Column,
        Rhomb,
        Line,
        Square
    };
}
#endif