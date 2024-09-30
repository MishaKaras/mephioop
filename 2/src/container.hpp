#include <iostream>
#include <string>

namespace Prog2 {

    enum class Categories {Empty, Dangerous, Single, Bulk, Liquid, Gas};

    class Container {
        private:
            std::string name;
            double mass;
            double volume;
            std::string category;
            
        public:
            Container();
            Container(const std::string &name, const double mass, const double volume, const std::string &category);
            Container(const double mass, const double volume);
            
            double getMass() const { return mass; }
            double getVolume() const { return volume; }
            std::string getName() const { return name; }
            std::string getCategory() const { return category; }

            void setName(const std::string &name);
            void setMass(const double mass);
            void setVolume(const double volume);
            void setCategory(const std::string &category);

            std::ostream &output(std::ostream &os) const;

            void overload(Container &to, const double overload_mass);
            friend void operator >> (Container &from, Container &to);
            friend Container &operator >> (std::istream &is, Container &c);
            friend std::ostream &operator << (std::ostream &os, const Container &c);

            double density() const;
            void addMass(const double mass);
            void addMass(const double mass, const double volume);
            void Container::overload_compare(const Container &to);
    };
}