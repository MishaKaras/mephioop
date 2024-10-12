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
        this->max_mass = 1000;
        this->max_volume = 100;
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
    
    double Train::sum_mass() const{
        double res = 0;
        for (int i = 0; i < this->containers.size(); ++i)
            res += (*this)[i].getMass();
        return res;
    }

    const Container& Train::operator[] (size_t index) const {
        if (index >= this->containers.size())
            throw std::out_of_range("Index is out of range.");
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
        if (index >= this->containers.size())
            throw std::invalid_argument("There is no container in this spot.");
        // for (size_t i = index; i < this->curr_cnt - 1; i++)
        //     this->containers[i] = this->containers[i+1];
        // (this->curr_cnt)--;
        auto it = this->containers.begin();
        std::advance(it, index);
        this->containers.erase(it);
    }

    double Train::m_center() {
        double num = 0, den = 0;
        int length = 1;
        // for (int i = 0; i < this->curr_cnt; ++i)
        //     num += (*this)[i].getMass() * (i + 1);
        
        for (std::list<Container>::iterator it = this->containers.begin(); it != this->containers.end(); ++it) {
            //length = std::distance(this->containers.begin(), it) + 1;
            num += it->getMass() * length;
            ++length;
        }
        for (size_t i = 0; i < this->containers.size(); i++)
        {
            num += (*this)[i].getMass() * length;
            ++length;
        }
        
        den = this->sum_mass();
        return num / den;
    }

    std::ostream &Train::output(std::ostream &os) const {
        //os << "Train length: " << this->length << std::endl;
        os << "Train max weight: " << this->max_mass << std::endl;
        os << "Train max volume of container: " << this->max_volume << std::endl;
        os << "Current containers count: " << this->containers.size() << std::endl;
        for (auto const& i : this->containers)
            i.output(os);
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
        this->max_mass = max_mass;
        this->max_volume = max_volume;
        Container c;
        for (size_t i = 0; i < curr_cnt; i++)
        {
            is >> c;
            this->containers.push_back(c);
        }
    }

    int Train::safe_cnt() {
        int dang_cnt = 0, safe_cnt = 0;
        for (size_t i = 0; i < this->containers.size(); i++)
        {
            if ( (*this)[i].getCategory() == Categories::Dangerous )
                ++dang_cnt;
            else
                ++safe_cnt;
        }
        return safe_cnt - (2 * (dang_cnt - 1));
    }

    void Train::minimize() {
        for (size_t i = 0; i < this->containers.size() - 1; i++)
        {
            if (safe_cnt() <= 0)
                break;
            Container ci = (*this)[i];
            if (ci.getCategory() == Categories::Dangerous)
                continue;
            for (size_t j = i + 1; j < this->containers.size(); j++)
            {    
                double free_v = this->max_volume - ci.getVolume();
                if (free_v < EPSILON)
                    break;
                Container cj = (*this)[j];
                if (cj.getMass() > EPSILON) {
                    try
                    {
                        double ov_mass = std::min(free_v * cj.density(), cj.getMass());
                        cj.overload(ci, ov_mass);
                    }
                    catch(const std::exception& ia)
                    {
                        continue;
                    }
                }
                if (cj.getMass() < EPSILON) {
                    this->delete_container(j);
                    j--;
                }
                if (safe_cnt() <= 0)
                    break;  
            }
            
        }
    }


    void Train::safety() {
        int need_to_add = -safe_cnt();
        size_t cnt_1 = 10, cnt_2, safe_ptr;
        for (size_t i = 0; i < this->containers.size(); i++)
        {
            if ((*this)[i].getCategory() == Categories::Dangerous) {
                while (cnt_1 < 2)
                {
                    Container c;
                    if (need_to_add <= 0) {     //search for gap with >2 safe containers
                        cnt_2 = 10;
                        for (size_t j = 0; j < this->containers.size(); j++)
                        {
                            c = (*this)[i];
                            if (c.getCategory() != Categories::Dangerous) {
                                if (cnt_2 > 2) {
                                    safe_ptr = j;
                                    break;
                                }
                                else
                                    cnt_2++;
                            }
                            else
                                cnt_2 = 0;
                        }
                        c = (*this)[safe_ptr];
                    }
                    auto it = this->containers.begin();
                    std::advance(it, i - 1);
                    this->containers.insert(it, c);
                    if (need_to_add > 0)
                        need_to_add--;
                    else {
                        it = this->containers.begin();
                        std::advance(it, safe_ptr);
                        this->containers.erase(it);
                    }

                }
                cnt_1 = 0;
            }
            else    
                cnt_1++;
        }
    }

    Train &operator >> (std::istream &is, Train &t) {
        double max_mass = getdouble(is);
        if (max_mass < EPSILON)
            throw std::invalid_argument("Max mass cannot be <= 0.");
        double max_vol = getdouble(is);
        if (max_vol < EPSILON)
            throw std::invalid_argument("Max volume cannot be <= 0.");
        t.max_mass = max_mass;
        t.max_volume = max_vol;
        return t;
    }

    std::ostream &operator << (std::ostream &os, const Train &t) {
        os << "Max mass: " << t.getMax_mass() << std::endl;
        os << "Max volume: " << t.getMax_volume() << std::endl;
        os << "Current total mass: " << t.sum_mass() << std::endl;
        for (auto const& i : t.getContainers()) {
            os << i;
        }
        return os;
    }
}