#include <iostream>
#include <string>

#define EPSILON 0.000000001

namespace Prog2 {

    enum class Categories {Empty, Dangerous, Single, Bulk, Liquid, Gas};

    class Container {
        private:
            std::string name;
            double mass;
            double volume;
            Categories category;
        public:
            Container();
            Container(const std::string &name, const double mass, const double volume, const Categories category);
            Container(const double mass, const double volume);
            
            double getMass() const { return mass; }
            double getVolume() const { return volume; }
            std::string getName() const { return name; }
            Categories getCategory() const { return category; }

            void setName(const std::string &name);
            void setMass(const double mass);
            void setVolume(const double volume);
            void setCategory(const Categories category);

            std::ostream &output(std::ostream &os) const;
            void input(std::istream &is);

            void overload(Container &to, const double overload_mass);
            friend void operator >> (Container &from, Container &to);
            friend Container &operator >> (std::istream &is, Container &c);
            friend std::ostream &operator << (std::ostream &os, const Container &c);

            double density() const;
            void addMass(const double mass);
            void addMass(const double mass, const double volume);
            //void overload_compare(const Container &to);
    };
}