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

    Train::Train (Train &other) : max_mass(other.max_mass), max_volume(other.max_volume) {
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
        for (auto it = cont_list.begin(); it != cont_list.end(); it++)
            res += (*it).getMass();
        return res;
    }

    Container Train::operator[] (size_t index) const {
        if (index >= cont_list.size())
            throw std::out_of_range("Index is out of range.");
        List<Container>::Iterator res = cont_list.find(index);        
        return *res;
    }

    // List<Container>::Iterator Train::operator[] (size_t index) const {
    //     if (index >= cont_list.size())
    //         throw std::out_of_range("Index is out of range.");
    //     List<Container>::Iterator res = cont_list.find(index);        
    //     return res;
    // }
    
    void Train::delete_container(size_t index) {
        if (index >= cont_list.size())
            throw std::invalid_argument("There is no container in this spot.");
        cont_list.erase(index);
    }

    double Train::m_center() {
        double num = 0, den = 0;
        int length = 1;
        // for (size_t i = 0; i < cont_list.size(); i++)
        // {
        //     num += (*this)[i].getMass() * length;
        //     ++length;
        // }
        for (auto it = cont_list.begin(); it != cont_list.end(); it++) {
            num += (*it).getMass() * length;
            ++length;
        }
        den = sum_mass();
        return num / den;
    }

    std::ostream &Train::output(std::ostream &os) const {
        os << "Train max weight: " << max_mass << std::endl;
        os << "Train max volume of container: " << max_volume << std::endl;
        os << "Current containers count: " << cont_list.size() << std::endl;
        for (auto it = cont_list.begin(); it != cont_list.end(); it++)
            (*it).output(os);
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
        for (auto it = cont_list.begin(); it != cont_list.end(); it++)
        {
            if ( (*it).getCategory() == Categories::Dangerous )
                ++dang_cnt;
            else
                ++safe_cnt;
        }
        return safe_cnt - (2 * (dang_cnt - 1));
    }

    void Train::minimize() {
        //for (auto ci = cont_list.begin(); ci != cont_list.end(); ci++)
        for (size_t i = 0; i < cont_list.size() - 1; i++)
        {            
            if (safe_cnt() <= 0)
                break;
            Container ci = (*this)[i];
            if (ci.getCategory() == Categories::Dangerous)
                continue;
            //for (auto cj = ci + 1; cj != cont_list.end(); cj++)
            for (size_t j = i + 1; j < cont_list.size(); j++)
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
                    delete_container(j);
                    j--;
                }
                if (safe_cnt() <= 0)
                    break;  
            }
        }
    }

    void Train::safety() {
        Container first_d;
        int found_id = 0;
        int add_cnt = -safe_cnt();
        for (auto it = cont_list.begin(); it != cont_list.end(); it++)
        {
            if ((*it).getCategory() == Categories::Dangerous) {
                first_d = *it;
                found_id = true;
                break;
            }
            found_id++;
        }
        if (found_id == cont_list.size())
            return ;
        else if (found_id > 0) {
            cont_list.insert(first_d, 0);
            delete_container(++found_id);
        }
        for (size_t i = 0; i < cont_list.size(); i++)
        {
            Container curr = (*this)[i];
            if (curr.getCategory() == Categories::Dangerous && i % 3 != 0) {
                if (add_cnt > 0) {
                    Container ins;
                    cont_list.insert(ins, i);
                    add_cnt--;
                }
                else {
                    int swap_id = 0;
                    for (auto it = cont_list.begin(); it != cont_list.end(); it++)
                    {
                        if ((*it).getCategory() != Categories::Dangerous && swap_id % 3 == 0) 
                            break;
                        swap_id++;
                    }
                    Container swap = (*this)[swap_id];
                    cont_list.insert(curr, swap_id);
                    delete_container(i+1);
                    cont_list.insert(swap, i+1);
                    delete_container(++swap_id);
                }
            }
        }
    }

    // void Train::safety() {
    //     int need_to_add = -safe_cnt();
    //     size_t first_d = -1, last_d = -1;
    //     for (size_t i = 0; i < cont_list.size(); i++ ) {
    //         if ((*this)[i].getCategory() == Categories::Dangerous) {
    //             first_d = i;
    //             break;
    //         }
    //     }
    //     for (int i = cont_list.size() - 1; i >= 0; i--) {
            
    //         if ((*this)[i].getCategory() == Categories::Dangerous) {
    //             last_d = i;
    //             break;
    //         }
    //     }
    //     if (first_d != last_d) {
    //         size_t cnt_1 = 10;
    //         for (size_t i = 0; i < cont_list.size(); i++)
    //         {
    //             if ((*this)[i].getCategory() == Categories::Dangerous) {
    //                 while (cnt_1 < 2)
    //                 {
    //                     Container c;
    //                     size_t safe_ptr = -1;
    //                     if (need_to_add <= 0) {     //search for gap with >2 safe containers
    //                         size_t cnt_2 = 0;
    //                         for (size_t j = 0; j < cont_list.size(); j++)
    //                         {
    //                             if ((*this)[j].getCategory() != Categories::Dangerous) {
    //                                 if (cnt_2 > 2 || j < first_d || j > last_d) {
    //                                     safe_ptr = j;
    //                                     break;
    //                                 }
    //                                 else
    //                                     cnt_2++;
    //                             }
    //                             else
    //                                 cnt_2 = 0;
    //                         }
    //                         c = (*this)[safe_ptr];
    //                     }
    //                     cont_list.insert(c, i);
    //                     ++i;
    //                     std::cout << "Size: " << cont_list.size() << std::endl;
    //                     if (need_to_add > 0)
    //                         need_to_add--;
    //                     else {
    //                         delete_container(safe_ptr);
    //                         //cont_list.erase(safe_ptr);
    //                     }
    //                     cnt_1++;
    //                 }
    //                 cnt_1 = 0;
    //             }
    //             else    
    //                 cnt_1++;
    //         }
    //     }
    // }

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
            cont_list = from.cont_list;
            from.cont_list.clean();
        }
        return *this;
    }
}