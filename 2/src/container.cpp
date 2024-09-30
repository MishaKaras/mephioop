#include <iostream>
#include <algorithm>
#include <limits>
#include <string>
#include <cmath>

#include "container.hpp"
#include "io.hpp"

namespace Prog2 {
    Container::Container() : name("Unidentified"), mass(0), volume(0), category("Empty") {}



    Container::Container(const std::string &name, const double mass, const double volume, const std::string &category) {
        if (name.empty())
            throw std::invalid_argument("Empty name.");
        if (category.empty())
            throw std::invalid_argument("Empty category.");
        if (mass < 0 || volume < 0 || mass * volume == 0 && mass + volume != 0)
            throw std::invalid_argument("Incorrect mass or volume.");
        this->name = name;
        this->category = category;
        this->mass = mass;
        this->volume = volume;
    }

    Container::Container(const double mass, const double volume) {
        if (mass < 0 || volume < 0 || mass * volume < 0.000000001 && mass + volume > 0.000000001)
            throw std::invalid_argument("Incorrect mass or volume.");
        this->mass = mass;
        this->volume = volume;
        this->name = "Unidentified";
        this->category = "Dangerous";
    }

    void Container::setName(const std::string &name) {
        if (name.empty())
            throw std::invalid_argument("Empty name.");
        this->name = name;
    }

    void Container::setCategory(const std::string &category) {
        if (category.empty())
            throw std::invalid_argument("Empty category.");
        this->category = category;
        if (category == "Empty")
        {
            this->mass = 0;
            this->volume = 0;
        }
    }

    void Container::setMass(const double mass) {
        if (mass < 0)
            throw std::invalid_argument("Mass is less than 0.");
        this->mass = mass;
        if (mass < 0.000000001)
            this->volume = 0;
    }

    void Container::setVolume(const double volume) {
        if (volume < 0)
            throw std::invalid_argument("Volume is less than 0.");
        this->volume = volume;
        if (volume < 0.000000001)
            this->mass = 0;
    }

    std::ostream &Container::output(std::ostream &os) const{
        os << this->name << std::endl;
        os << this->mass << std::endl;
        os << this->volume << std::endl;
        os << this->category << std::endl;
        return os;
    }

    void Container::overload_compare(/*const Container &from, */const Container &to) {
        if (this->category == "Dangerous" || to.category == "Dangerous")
            throw std::invalid_argument("Its forbidden to overload dangerous cargos.");
        if (to.category != "Empty") {
            if (this->category == "Single" && to.category != "Single" || \
                this->category != "Single" && to.category == "Single")
                throw std::invalid_argument("Incompatible categories.");
            else if (this->category != "Single" && to.category != "Single") {
                if (this->name != to.name)
                    throw std::invalid_argument("Incompatible cargos.");
            }
        }
    }

    void change_category(const Container &from, Container &to) {
        if (from.getCategory() == "bulk" && to.getCategory() == "liquid" || \
            from.getCategory() == "bulk" && to.getCategory() == "gas" || \
            from.getCategory() == "liquid" && to.getCategory() == "gas")
            to.setCategory(from.getCategory());
    }

    void operator >> (Container &from, Container &to) {
        from.overload_compare(to);
        to.mass += from.mass;
        to.volume += from.volume;
        change_category(from, to);
        from.mass = 0;
        from.volume = 0;
    }

    Container &operator >> (std::istream &is, Container &c) {
        std::string name = readline(is);
        double mass = getdouble(is);
        double volume = getdouble(is);
        std::string category = readline(is);
        c.name = name;
        c.mass = mass;
        c.volume = volume;
        c.category = category;
        return c;
    }

    std::ostream &operator << (std::ostream &os, const Container &c) {
        os << "Name: " << c.name << std::endl;
        os << "Mass: " << c.mass << std::endl;
        os << "Volume: " << c.volume << std::endl;
        os << "Category: " << c.category << std::endl;
        return os;
    }

    void Container::overload(Container &to, const double overload_mass) {
        this->overload_compare(to);
        if (overload_mass - this->mass > 0.000000001)
            throw std::invalid_argument("Impossible to overload this mass.");
        else if (abs(overload_mass - this->mass) < 0.000000001)
            *this >> to;
        else {
            to.mass += overload_mass;
            this->mass -= overload_mass;
            // Хз, что делать с объемом
        }
    }

    double Container::density() const {
        if (this->volume < 0.000000001)
            throw std::runtime_error("The volume is 0.");
        return this->mass / this->volume;
    }

    void Container::addMass(const double mass) {
        if (this->volume < 0.000000001)
            throw std::runtime_error("The volume is 0.");
        double dens = this->density();
        this->mass += mass;
        this->volume += mass / dens;
    }

    void Container::addMass(const double mass, const double volume) {
        this->mass += mass;
        this->volume += volume;
    }
}
