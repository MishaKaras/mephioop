#include <iostream>
#include <algorithm>
#include <limits>
#include <string>
#include <cmath>


#include "io.hpp"
#include "train.hpp"
#include "list.hpp"

namespace Prog2 {

    Train::Train(Container &c) {
        //this->containers.push_back(c);
        this->cont_list.push_back(c);
        this->max_mass = 1000;
        this->max_volume = 100;
    }

    Train::Train(double max_mass, double max_volume) {
        if ( max_mass < 0 || max_volume < 0 || (max_mass * max_volume < EPSILON && max_mass + max_volume > EPSILON) )
            throw std::invalid_argument("Incorrect maximum mass or volume.");
        this->max_mass = max_mass;
        this->max_volume = max_volume;
    }

    Train::Train (const Train &other) : max_mass(other.max_mass), max_volume(other.max_volume) {
        if (other.cont_list.size())
            cont_list = other.cont_list;
    }

    Train::Train(Train &&from) noexcept/* : cont_list(from.cont_list), max_mass(from.max_mass), max_volume(from.max_volume) */{
        cont_list = from.cont_list;
        max_mass = from.max_mass;
        max_volume = from.max_volume;
        from.max_mass = 0;
        from.max_volume = 0;
        from.cont_list.clean();
    }

    Train :: ~Train() {
        cont_list.~List();
    }
    
    double Train::sum_mass() const{
        double res = 0;
        for (size_t i = 0; i < cont_list.size(); ++i)
            res += (*this)[i].getMass();
        return res;
    }

    Container& Train::operator[] (size_t index) const {
        if (index >= cont_list.size())
            throw std::out_of_range("Index is out of range.");
        // auto it = this->containers.begin();
        // std::advance(it, index);
        // return *it;
        Container &res = cont_list.find(index);
        return res;
    }

    // void operator += (Train &dest, Container &cont) {
    //     if (cont.getMass() > dest.max_mass - dest.sum_mass())
    //         throw std::invalid_argument("Too much weight.");
    //     if (cont.getVolume() > dest.max_volume)
    //         throw std::invalid_argument("Too big volume.");
    //     //dest.containers.push_back(cont);
    //     dest.cont_list.push_back(cont);
    // }

    

    void Train::delete_container(size_t index) {
        if (index >= cont_list.size())
            throw std::invalid_argument("There is no container in this spot.");
        cont_list.erase(index);
    }

    double Train::m_center() {
        double num = 0, den = 0;
        int length = 1;
        for (size_t i = 0; i < cont_list.size(); i++)
        {
            num += (*this)[i].getMass() * length;
            ++length;
        }        
        den = sum_mass();
        return num / den;
    }

    std::ostream &Train::output(std::ostream &os) const {
        os << "Train max weight: " << max_mass << std::endl;
        os << "Train max volume of container: " << max_volume << std::endl;
        os << "Current containers count: " << cont_list.size() << std::endl;
        for (size_t i = 0; i < cont_list.size(); i++)
            (*this)[i].output(os);
        return os;
    }

    void Train::input(std::istream &is) {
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
            cont_list.push_back(c);
        }
    }

    int Train::safe_cnt() {
        int dang_cnt = 0, safe_cnt = 0;
        for (size_t i = 0; i < cont_list.size(); i++)
        {
            if ( (*this)[i].getCategory() == Categories::Dangerous )
                ++dang_cnt;
            else
                ++safe_cnt;
        }
        return safe_cnt - (2 * (dang_cnt - 1));
    }

    void Train::minimize() {
        for (size_t i = 0; i < cont_list.size() - 1; i++)
        {
            if (safe_cnt() <= 0)
                break;
            Container &ci = (*this)[i];
            if (ci.getCategory() == Categories::Dangerous)
                continue;
            for (size_t j = i + 1; j < cont_list.size(); j++)
            {    
                double free_v = this->max_volume - ci.getVolume();
                if (free_v < EPSILON)
                    break;
                Container &cj = (*this)[j];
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
                    delete_container(j);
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
        size_t first_d = -1, last_d = -1;
        for (size_t i = 0; i < cont_list.size(); i++ ) {
            if ((*this)[i].getCategory() == Categories::Dangerous) {
                first_d = i;
                std::cout << "First_d: " << first_d << std::endl;
                break;
            }
        }
        for (int i = cont_list.size() - 1; i >= 0; i--) {
            if ((*this)[i].getCategory() == Categories::Dangerous) {
                last_d = i;
                std::cout << "Last_d: " << last_d << std::endl;
                break;
            }
        }
        if (first_d != last_d) {
            for (size_t i = 0; i < cont_list.size(); i++)
            {
                if ((*this)[i].getCategory() == Categories::Dangerous) {
                    while (cnt_1 < 2)
                    {
                        Container c;
                        if (need_to_add <= 0) {     //search for gap with >2 safe containers
                            cnt_2 = 10;
                            for (size_t j = 0; j < cont_list.size(); j++)
                            {
                                //c = (*this)[j];
                                if ((*this)[j].getCategory() != Categories::Dangerous) {
                                    if (cnt_2 > 2 || j < first_d || j > last_d) {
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
                        cont_list.insert(c, i);
                        if (need_to_add > 0)
                            need_to_add--;
                        else {
                            cont_list.erase(safe_ptr);
                        }

                    }
                    cnt_1 = 0;
                }
                else    
                    cnt_1++;
            }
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
        size_t curr_cnt = size_t(getint(is, 1));
        Container c;
        for (size_t i = 0; i < curr_cnt; i++)
        {
            is >> c;
            t.cont_list.push_back(c);
        }
        return t;
    }

    std::ostream &operator << (std::ostream &os, const Train &t) {
        os << "Max mass: " << t.getMax_mass() << std::endl;
        os << "Max volume: " << t.getMax_volume() << std::endl;
        os << "Current total mass: " << t.sum_mass() << std::endl;
        for (size_t i = 0; i < t.cont_list.size(); i++)
            os << t[i];
        return os;
    }

    Train &Train::operator=(const Train& other) {
        if (this != &other) {
            max_mass = other.max_mass;
            max_volume = other.max_volume;
            cont_list = other.cont_list;
        }
        return *this;
    }

    Train& Train::operator = (Train &&from) noexcept {
        if (this != &from) {
            max_mass = from.max_mass;
            max_volume = from.max_volume;
            from.max_mass = 0;
            from.max_volume = 0;
            cont_list = std::move(from.cont_list);
            //from.cont_list.clean();
        }
        return *this;
    }
}