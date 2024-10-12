#ifndef TRAIN_HPP
#define TRAIN_HPP
#include <iostream>
#include <string>
#include <algorithm>
#include <list>

#include "container.hpp"

namespace Prog2 {
    class Train {
        private:
            //size_t length;
            //size_t curr_cnt;
            //Container containers[100];
            std::list<Container> containers;
            double max_mass;
            double max_volume;
            int safe_cnt();
        public:
            Train() : max_mass(1000), max_volume(100) {};
            explicit Train(const Container &c);
            Train(double max_mass, double max_volume);
            //~Train();
            std::list<Container> getContainers() const { return containers; }
            double getMax_mass() const { return max_mass; }
            double getMax_volume() const { return max_volume; }
            friend void operator += (Train &dest, const Container &cont);
            Train &operator += (const Container &cont) {
                if (cont.getMass() > this->max_mass - this->sum_mass())
                    throw std::invalid_argument("Too much weight.");
                if (cont.getVolume() > this->max_volume)
                    throw std::invalid_argument("Too big volume.");
                
                this->containers.push_back(cont);
                return *this;
            }

            const Container& operator[] (size_t index) const;

            friend Train &operator >> (std::istream &is, Train &t);
            friend std::ostream &operator << (std::ostream &os, const Train &c);
            Train &operator=(const Train& other) {
                max_mass = other.max_mass;
                max_volume = other.max_volume;
                std::copy(other.containers.begin(), other.containers.end(), containers);
                return *this;
            }

            double sum_mass() const;
            void delete_container(size_t index);
            double m_center();
            void minimize();
            void safety();

            std::ostream &output(std::ostream &os) const;
            void input(std::istream &is);
    };
}
#endif