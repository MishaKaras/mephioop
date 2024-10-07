#include <iostream>
#include <algorithm>
#include <limits>
#include <string>
#include <cmath>

#include "container.hpp"
#include "io.hpp"
#include "train.hpp"

namespace Prog2 {
    Train::Train() : length(1), vector(new Container[1]), max_mass(100), max_volume(100), curr_cnt(0) {}

    Train::Train(size_t length, double max_mass, double max_volume) {
        this->length = length;
        if ( max_mass < 0 || max_volume < 0 || (max_mass * max_volume < EPSILON && max_mass + max_volume > EPSILON) )
            throw std::invalid_argument("Incorrect maximum mass or volume.");
        this->max_volume = max_volume;
        this->max_mass = max_mass;
        this->vector = new Container[length];
        this->curr_cnt = 0;
    }

    Train :: ~Train() {
        delete[] this->vector;
    }
    
    double Train::sum_mass() {
        double res = 0;
        for (int i = 0; i < this->curr_cnt; ++i)
            res += (*this)[i].getMass();
        return res;
    }

    Container& Train::operator[] (size_t index) {
        return (this->vector)[index];
    }

    void operator += (Train &dest, const Container &cont) {
        if (cont.getMass() > dest.max_mass - dest.sum_mass())
            throw std::invalid_argument("Too much weight.");
        if (cont.getVolume() > dest.max_volume)
            throw std::invalid_argument("Too big volume.");
        if (dest.curr_cnt == dest.length)
            throw std::runtime_error("There are maximum containers.");
        dest[dest.curr_cnt++] = cont;
    }

    void Train::delete_container(size_t index) {
        if (index >= this->curr_cnt)
            throw std::invalid_argument("There is no container in this spot.");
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
        os << "Train length: " << this->length << std::endl;
        os << "Train max weight: " << this->max_mass << std::endl;
        os << "Train max volume of container: " << this->max_volume << std::endl;
        os << "Current containers count: " << this->curr_cnt << std::endl;
        for (size_t i = 0; i < this->curr_cnt; i++)
            (*this)[i].output(os);
        return os;
    }
}