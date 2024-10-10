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
            int *find_danger_pos();
        public:
            Train() : max_mass(1000), max_volume(100) {};
            explicit Train(const Container &c);
            Train(double max_mass, double max_volume);
            //~Train();
            //std::list<Container> getContainers() const { return containers; }
            friend void operator += (Train &dest, const Container &cont);
            Train &operator += (const Container &cont) {
                if (cont.getMass() > this->max_mass - this->sum_mass())
                    throw std::invalid_argument("Too much weight.");
                if (cont.getVolume() > this->max_volume)
                    throw std::invalid_argument("Too big volume.");
                
                this->containers.push_back(cont);
                return *this;
            }

            Container& operator[] (size_t index);
            
            double sum_mass();
            void delete_container(size_t index);
            double m_center();
            void minimize();
            void safety();
            void safety_2();

            std::ostream &output(std::ostream &os);
            void input(std::istream &is);
    };
}