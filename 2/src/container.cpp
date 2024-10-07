#include <iostream>
#include <algorithm>
#include <limits>
#include <string>
#include <cmath>

#include "container.hpp"
#include "io.hpp"

namespace Prog2 {
    Container::Container() : name("Unidentified"), mass(0), volume(0), category(Categories::Empty) {}

    Container::Container(const std::string &name, const double mass, const double volume, const Categories category) {
        if (name.empty())
            throw std::invalid_argument("Empty name.");
        if ( mass < 0 || volume < 0 || (mass * volume < EPSILON && mass + volume > EPSILON) )
            throw std::invalid_argument("Incorrect mass or volume.");
        this->name = name;
        this->category = category;
        this->mass = mass;
        this->volume = volume;
    }

    Container::Container(const double mass, const double volume) {
        if ( mass < 0 || volume < 0 || (mass * volume < EPSILON && mass + volume > EPSILON) )
            throw std::invalid_argument("Incorrect mass or volume.");
        this->mass = mass;
        this->volume = volume;
        this->name = "Unidentified";
        this->category = Categories::Dangerous;
    }

    void Container::setName(const std::string &name) {
        if (name.empty())
            throw std::invalid_argument("Empty name.");
        this->name = name;
    }

    void Container::setCategory(const Categories category) {
        this->category = category;
        if (category == Categories::Empty)
        {
            this->mass = 0;
            this->volume = 0;
        }
    }

    void Container::setMass(const double mass) {
        if (mass < 0)
            throw std::invalid_argument("Mass is less than 0.");
        this->mass = mass;
        // if (mass < EPSILON)
        //     this->volume = 0;
    }

    void Container::setVolume(const double volume) {
        if (volume < 0)
            throw std::invalid_argument("Volume is less than 0.");
        this->volume = volume;
        // if (volume < EPSILON)
        //     this->mass = 0;
    }

    void print_category(std::ostream &os, const Categories category) {
        switch (category)
        {
            case Categories::Empty:
                os << "Empty" << std::endl;
                break;
            case Categories::Bulk:
                os << "Bulk" << std::endl;
                break;
            case Categories::Dangerous:
                os << "Dangerous" << std::endl;
                break;
            case Categories::Gas:
                os << "Gas" << std::endl;
                break;
            case Categories::Liquid:
                os << "Liquid" << std::endl;
                break;
            case Categories::Single:
                os << "Single" << std::endl;
                break;
        }
    }

    std::ostream &Container::output(std::ostream &os) const{
        os << "Name: " << this->name << std::endl;
        os << "Mass: " << this->mass << std::endl;
        os << "Volume: " << this->volume << std::endl << "Category: ";
        print_category(os, this->category);
        return os;
    }

    // void Container::overload_compare(const Container &to) {
    //     if (this->category == Categories::Dangerous || to.category == Categories::Dangerous)
    //         throw std::invalid_argument("Its forbidden to overload dangerous cargos.");
    //     if (to.category != Categories::Empty) {
    //         if ( (this->category == Categories::Single && to.category != Categories::Single) || 
    //             (this->category != Categories::Single && to.category == Categories::Single) )
    //             throw std::invalid_argument("Incompatible categories.");
    //         else if (this->category != Categories::Single && to.category != Categories::Single) {
    //             if (this->name != to.name)
    //                 throw std::invalid_argument("Incompatible cargos.");
    //         }
    //     }
    // }

    void overload_compare(const Container &from, const Container &to) {
        Categories c_from = from.getCategory();
        Categories c_to = to.getCategory();
        if (c_from == Categories::Dangerous || c_to == Categories::Dangerous)
            throw std::invalid_argument("Its forbidden to overload dangerous cargos.");
        if (c_to != Categories::Empty) {
            if ( (c_from == Categories::Single && c_to != Categories::Single) || \
                (c_from != Categories::Single && c_to == Categories::Single) )
                throw std::invalid_argument("Incompatible categories.");
            else if (c_from != Categories::Single && c_to != Categories::Single) {
                if (from.getName() != to.getName())
                    throw std::invalid_argument("Incompatible cargos.");
            }
        }
    }

    void change_category(const Container &from, Container &to) {
        if ( (from.getCategory() == Categories::Bulk && to.getCategory() == Categories::Liquid) || \
            (from.getCategory() == Categories::Bulk && to.getCategory() == Categories::Gas) || \
            (from.getCategory() == Categories::Liquid && to.getCategory() == Categories::Gas) )
            to.setCategory(from.getCategory());
    }

    void operator >> (Container &from, Container &to) {
        //from.overload_compare(to);
        overload_compare(from, to);
        to.mass += from.mass;
        to.volume += from.volume;
        change_category(from, to);
        from.mass = 0;
        from.volume = 0;
    }

    Categories read_category(std::istream &is) {
        std::string str_cat = readline(is);
        str_cat = trim(str_cat);
        if (str_cat == "Empty") return Categories::Empty;
        else if (str_cat == "Single") return Categories::Single;
        else if (str_cat == "Bulk") return Categories::Bulk;
        else if (str_cat == "Dangerous") return Categories::Dangerous;
        else if (str_cat == "Gas") return Categories::Gas;
        else if (str_cat == "Liquid") return Categories::Liquid;
        throw std::invalid_argument("Invalid category: " + str_cat);
    }

    Container &operator >> (std::istream &is, Container &c) {
        std::string name = readline(is);
        double mass = getdouble(is);
        double volume = getdouble(is);
        c.name = name;
        c.mass = mass;
        c.volume = volume;
        c.category = read_category(is);
        return c;
    }

    void Container::input(std::istream &is) {
        is >> (*this);
    }

    std::ostream &operator << (std::ostream &os, const Container &c) {
        os << "Name: " << c.name << std::endl;
        os << "Mass: " << c.mass << std::endl;
        os << "Volume: " << c.volume << std::endl;
        os << "Category: ";
        print_category(os, c.category);
        return os;
    }

    void Container::overload(Container &to, const double overload_mass) {
        if (overload_mass - this->mass > EPSILON)
            throw std::invalid_argument("Impossible to overload this mass.");
        else if (abs(overload_mass - this->mass) < EPSILON)
            *this >> to;
        else {
            //this->overload_compare(to);
            overload_compare(*this, to);
            to.mass += overload_mass;
            double over_dens = this->density();
            this->mass -= overload_mass;
            double over_vol = overload_mass / over_dens;
            this->volume -= over_vol;
            to.volume += over_vol;
            change_category(*this, to);
        }
    }

    double Container::density() const {
        if (this->volume < EPSILON)
            throw std::runtime_error("The volume is 0.");
        return this->mass / this->volume;
    }

    void Container::addMass(const double mass) {
        // if (this->volume < EPSILON)
        //     throw std::runtime_error("The volume is 0.");
        double dens = this->density();
        this->mass += mass;
        this->volume += mass / dens;
    }

    void Container::addMass(const double mass, const double volume) {
        this->mass += mass;
        this->volume += volume;
    }
}
