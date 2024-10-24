/**
 * @file container.hpp
 * @brief Declaration of the Container class and its associated functions.
 * 
 * This file contains the definition of the Container class, which represents 
 * a container with properties such as name, mass, volume, and category.
 */
#include <iostream>
#include <string>

#define EPSILON 0.000000001

namespace Prog2 {
    /**
     * @enum Categories
     * @brief Enumeration of container categories.
     * 
     * This enumeration defines different categories for containers: 
     *      Empty, Dangerous, Single, Bulk, Liquid, Gas.
     */
    enum class Categories {Empty, Dangerous, Single, Bulk, Liquid, Gas};

    /**
     * @class Container
     * @brief A class representing a container with various properties.
     * 
     * The Container class holds information about a container's name, mass, 
     * volume, and its category. It provides methods for accessing and modifying 
     * these properties, as well as for input and output operations.
     */
    class Container {
        private:
            std::string name; ///< The name of the container.
            double mass; ///< The mass of the container.
            double volume; ///< The volume of the container.
            Categories category; ///< The category of the container.
        public:
            /// @brief Default constructor for the Container class.
            Container();
            /** @brief Parameterized constructor for the Container class.
            * @param name The name of the container.
            * @param mass The mass of the container.
            * @param volume The volume of the container.
            * @param category The category of the container.
            * @throws std::invalid_argument if name is empty or mass < 0 or volume < 0 
            */
            Container(const std::string &name, const double mass, const double volume, const Categories category);
            /// @brief Constructor with mass and volume. 
            /// @param mass The mass of the container.
            /// @param volume The volume of the container.
            /// @throws std::invalid_argument if mass < 0 or volume < 0
            /// Sets name to "Unidentified" and category to Dangerous
            Container(const double mass, const double volume);
            /// @brief Gets the mass of the container.
            /// @return The mass of the container.
            double getMass() const { return mass; }
            /// @brief Gets the volume of the container.
            /// @return The volume of the container.
            double getVolume() const { return volume; }
            /// @brief Gets the name of the container.
            /// @return The name of the container.
            std::string getName() const { return name; }
            /// @brief Gets the category of the container.
            /// @return The category of the container.
            Categories getCategory() const { return category; }
            /// @brief Sets the name of the container.
            /// @param name The new name for the container.
            /// @throws std::invalid_argument if new name is empty
            void setName(const std::string &name);
            /// @brief Sets the mass of the container.
            /// @param mass The new mass for the container.
            /// @throws std::invalid_argument if mass < 0
            void setMass(const double mass);
            /// @brief Sets the volume of the container.
            /// @param volume The new volume for the container.
            /// @throws std::invalid_argument if volume < 0
            void setVolume(const double volume);
            /// @brief Sets the category of the container.
            /// @param category The new category for the container.
            /// If category is Empty sets mass and volume to 0.
            void setCategory(const Categories category);
            /// @brief Outputs the container's information to the given output stream.
            /// @param os The output stream to write to.
            /// @return The output stream after writing.
            std::ostream &output(std::ostream &os) const;
            /// @brief Inputs the container's information from the given input stream.
            /// @param is The input stream to read from.
            void input(std::istream &is);
            /// @brief Overloads the given mass to another container from this container.
            /// @param to The container where overload.
            /// @param overload_mass The mass to overload.
            /// @throws std::invalid_argument if overload_mass is more than mass in container
            void overload(Container &to, const double overload_mass);
            /// @brief Operator >> overloading to overload whole mass to another container from this container.
            /// @param from The container from which mass is overloaded.
            /// @param to The container where overload.
            friend void operator >> (Container &from, Container &to);
            /// @brief Overloads the input operator >> to read from a stream into a Container.
            /// @param is The input stream to read from.
            /// @param c The container to read into.
            /// @return The result container
            friend Container &operator >> (std::istream &is, Container &c);
            /// @brief Overloads the output operator << to write a Container to a stream.
            /// @param os The output stream.
            /// @param c The container to write.
            /// @return The updated output stream.
            friend std::ostream &operator << (std::ostream &os, const Container &c);
            /// @brief Calculates the density of the containers content.
            /// @return The density of the container.
            /// @throws std::runtime_error if the volume is 0.
            double density() const;
            /// @brief Adds mass to the container.
            /// @param mass The mass to add.
            void addMass(const double mass);
            /// @brief Adds mass and volume to the container.
            /// @param mass The mass to add.
            /// @param volume The volume to add.
            void addMass(const double mass, const double volume);
    };
}