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

    std::ostream &Train::output(std::ostream &os){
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
            Container &ci = (*this)[i];
            if (ci.getCategory() == Categories::Dangerous)
                continue;
            for (size_t j = i + 1; j < this->containers.size(); j++)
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
                    this->delete_container(j);
                    j--;
                }
                if (safe_cnt() <= 0)
                    break;  
            }
            
        }
    }



    void Train::safety() {
        bool flag = false;
        int need_to_add = -safe_cnt();
        //auto er_it = this->containers.begin();
        size_t ind_s = 0;
        size_t ind_e = 0;
        do
        {
            for (size_t i = 0; i < this->containers.size() - 1; i++)
            {
                Container &ci = (*this)[i];
                if (ci.getCategory() != Categories::Dangerous)
                    continue;
                Container &cj = ci;
                size_t j_ind = i;
                for (size_t j = i + 1; j < this->containers.size(); j++)
                {
                    if ((*this)[j].getCategory() == Categories::Dangerous) {
                        cj = (*this)[j];
                        j_ind = j;
                        break;
                    }
                }
                if (j_ind != i) {
                    while (j_ind - i < 3) {
                        if (need_to_add > 0) {
                            Container c;
                            auto it = this->containers.begin();
                            std::advance(it, i + 1);
                            this->containers.insert(it, c);
                            need_to_add--;
                        }
                        else if ((*this)[0].getCategory() != Categories::Dangerous) {
                            Container c((*this)[0]);
                            //er_it = this->containers.begin();
                            auto it = this->containers.begin();
                            std::advance(it, i + 1);
                            this->containers.insert(it, c);
                            it = this->containers.begin();
                            this->containers.erase(it);
                        }
                        else if ((*this)[this->containers.size()-1].getCategory() != Categories::Dangerous) {
                            Container c((*this)[this->containers.size()-1]);
                            //er_it = this->containers.end();
                            auto it = this->containers.begin();
                            std::advance(it, i + 1);
                            this->containers.insert(it, c);
                            it = this->containers.end();
                            this->containers.erase(it);
                        }
                        else {
                            int first = 0, sec = -1;
                            for (size_t k = 0; k < this->containers.size() - 1; k++)
                            {
                                if (k == i)
                                    continue;
                                if ((*this)[k].getCategory() == Categories::Dangerous) {
                                    first = k;
                                    for (size_t l = k + 1; l < this->containers.size(); l++) {
                                        if ((*this)[l].getCategory() == Categories::Dangerous) {
                                            
                                        }
                                    }
                                }
                            }
                            
                            
                        }
                    }
                }
            }
            
        } while (flag);
        
    }

    int *Train::find_danger_pos() {
        int *res = nullptr;
        int size = 0;
        for (size_t i = 0; i < this->containers.size(); i++)
        {
            if ((*this)[i].getCategory() == Categories::Dangerous)
                ++size;
        }
        res = new int[size];
        int ptr = 0;
        for (size_t i = 0; i < this->containers.size(); i++)
        {
            if ((*this)[i].getCategory() == Categories::Dangerous)
                res[ptr++] = i;
        }
        return res;
    }



    void Train::safety_2() {
        std::list<int> dang_pos;
        for (size_t i = 0; i < this->containers.size(); i++)
        {
            if ((*this)[i].getCategory() == Categories::Dangerous)
                dang_pos.push_back(i);
        }
        bool flag = false;
        do
        {
            int p1 = -1, p2 = 0;
            
        } while (flag);
        
        
    }
}