#include <iostream>
#include <algorithm>
#include <limits>
#include <string>
#include <cmath>

#include "container.hpp"
#include "io.hpp"
#include "train.hpp"

namespace Prog2 {
    Train::Train()/* : max_mass(1000), max_volume(100)*/ {}

    Train::Train(const Container &c) {
        this->containers.push_back(c);
    }

    Train::Train(double max_mass, double max_volume) {
        if ( max_mass < 0 || max_volume < 0 || (max_mass * max_volume < EPSILON && max_mass + max_volume > EPSILON) )
            throw std::invalid_argument("Incorrect maximum mass or volume.");
        this->max_volume = max_volume;
        this->max_mass = max_mass;
    }

    // Train :: ~Train() {
    //     delete[] this->containers;
    // }
    
    double Train::sum_mass() {
        double res = 0;
        for (int i = 0; i < this->containers.size(); ++i)
            res += (*this)[i].getMass();
        return res;
    }

    Container& Train::operator[] (size_t index) {
        auto it = this->containers.begin();
        std::advance(it, index);
        return *it;
    }

    void operator += (Train &dest, const Container &cont) {
        if (cont.getMass() > dest.max_mass - dest.sum_mass())
            throw std::invalid_argument("Too much weight.");
        if (cont.getVolume() > dest.max_volume)
            throw std::invalid_argument("Too big volume.");
        dest.containers.push_back(cont);
    }

    

    void Train::delete_container(size_t index) {
        if (index >= this->curr_cnt)
            throw std::invalid_argument("There is no container in this spot.");
        for (size_t i = index; i < this->curr_cnt - 1; i++)
            this->containers[i] = this->containers[i+1];
        (this->curr_cnt)--;
    }

    double Train::m_center() {
        double num = 0, den = 0;
        for (int i = 0; i < this->curr_cnt; ++i)
            num += (*this)[i].getMass() * (i + 1);
        den = this->sum_mass();
        return num / den;
    }

    std::ostream &Train::output(std::ostream &os){
        //os << "Train length: " << this->length << std::endl;
        os << "Train max weight: " << this->max_mass << std::endl;
        os << "Train max volume of container: " << this->max_volume << std::endl;
        os << "Current containers count: " << this->curr_cnt << std::endl;
        for (size_t i = 0; i < this->curr_cnt; i++)
            (*this)[i].output(os);
        return os;
    }

    void Train::input(std::istream &is) {
        //size_t length = size_t(getint(is, 1));
        //this->length = length;
        double max_mass = getdouble(is);
        if (max_mass < 0)
            throw std::invalid_argument("Max_mass is less than 0.");
        double max_volume = getdouble(is);
        if (max_volume < 0)
            throw std::invalid_argument("Max_volume is less than 0.");
        size_t curr_cnt = size_t(getint(is, 1));
        this->curr_cnt = curr_cnt;
        this->max_mass = max_mass;
        this->max_volume = max_volume;
        for (size_t i = 0; i < curr_cnt; i++)
            is >> this->containers[i];
    }
}