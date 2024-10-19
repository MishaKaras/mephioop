#ifndef TRAIN_HPP
#define TRAIN_HPP
#include <iostream>
#include <string>
#include <algorithm>
#include <list>

#include "container.hpp"
#include "list.hpp"

namespace Prog2 {
    class Train {
        private:
            //std::list<Container> containers;
            List<Container> cont_list;
            double max_mass;
            double max_volume;
            int safe_cnt();
        public:
            Train() : max_mass(1000), max_volume(100) {};
            explicit Train(Container &c);
            Train(double max_mass, double max_volume);
            Train(Train &other);
            Train(Train &&from) noexcept;
            ~Train();
            //std::list<Container> getContainers() const { return containers; }
            //List<Container> getContainersList() const { return cont_list; }
            double getMax_mass() const { return max_mass; }
            double getMax_volume() const { return max_volume; }
            size_t getTrainSize() const { return cont_list.size(); }
            //friend void operator += (Train &dest, Container &cont);
            Train &operator += (Container &cont) {
                if (cont.getMass() > this->max_mass - this->sum_mass())
                    throw std::invalid_argument("Too much weight.");
                if (cont.getVolume() > this->max_volume)
                    throw std::invalid_argument("Too big volume.");
                cont_list.push_back(cont);
                //std::cout << cont_list.end().getMass() << std::endl;
                //std::cout << cont_list.begin().getMass() << std::endl;
                return *this;
            }
            
            Container operator[] (size_t index) const;
            //List<Container>::Iterator operator[] (size_t index) const;

            friend Train &operator >> (std::istream &is, Train &t);
            friend std::ostream &operator << (std::ostream &os, const Train &c);
            Train &operator=(const Train& other);

            Train& operator = (Train &&from) noexcept;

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