#ifndef JET_HPP
#define JET_HPP
#include <iostream>
#include <vector>
namespace Model {
    class Jet {
        protected:
            size_t health;
            static /*constexpr*/ size_t max_health/* = 1000*/;
            size_t speed;
            static /*constexpr*/ size_t max_speed/* = 2000*/;
            static /*constexpr*/ size_t max_guns_cnt /*= 10*/;
            static /*constexpr*/ size_t max_rocket_launchers_cnt /*= 10*/;
            double detection_radius;
            std::vector<Weapon*> weapons;
        public:
            virtual void takeDamage(size_t damage) = 0;
            virtual void shootGun(Jet target) = 0;
            virtual void shootLauncher(Jet target) = 0;
            virtual void addWeapon(Weapon *weapon) = 0;
            int attackRadius() const;
            virtual double getDetectionRadius() const = 0;
            virtual ~Jet() = default;
    };
    
}
#endif