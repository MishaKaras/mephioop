/**
 * @file train.hpp
 * @brief Declaration of the Train class and its associated functions.
 * 
 * This file contains the definition of the Train class, which manages a list of 
 * containers with properties such as maximum mass and volume.
 */

#ifndef TRAIN_HPP
#define TRAIN_HPP
#include <iostream>
#include <string>
#include <algorithm>
#include <list>

#include "container.hpp"
#include "list.hpp"

namespace Prog2 {
    /**
     * @class Train
     * @brief A class representing a train that holds containers.
     * 
     * The Train class manages a collection of containers, enforcing limits on 
     * total mass and volume. It provides functionality to add containers, 
     * calculate total mass, and ensure safety measures.
     */
    class Train {
        private:
            List<Container> cont_list; ///< List of containers in the train.
            double max_mass; ///< Maximum total mass of containers in the train.
            double max_volume; ///< Maximum volume of one container in the train.
            int safe_cnt(); ///< Helper function to count safe containers.
        public:
            /// @brief Default constructor for the Train class.
            ///Sets max_mass to 1000 and max_volume to 100.
            Train() : max_mass(1000), max_volume(100) {};
            /// @brief Constructor that initializes the Train with one specific container.
            /// @param c The container to initialize the train with.
            explicit Train(Container &c);
            /// @brief Parameterized constructor for the Train class.
            /// @param max_mass Maximum total mass of containers.
            /// @param max_volume Maximum volume of one container.
            /// @throws std::invalid_argument if max_mass or max_volume < 0.
            Train(double max_mass, double max_volume);
            /// @brief Copy constructor for the Train class.
            /// @param other The train to copy from.
            Train(Train &other);
            /// @brief Move constructor for the Train class.
            /// @param from The train to move from.
            Train(Train &&from) noexcept;
            /// @brief Destructor for the Train class.
            ~Train();
            /// @brief Gets the maximum mass of the train.
            /// @return The maximum mass of the train.
            double getMax_mass() const { return max_mass; }
            /// @brief Gets the maximum volume of the train.
            /// @return The maximum volume of the train.
            double getMax_volume() const { return max_volume; }
            /// @brief Gets the current number of containers in the train.
            /// @return The size of the container list.
            size_t getTrainSize() const { return cont_list.size(); }
            /// @brief += operator overloading to add the container to the train.
            /// @param cont The container to add.
            /// @return A reference to the current Train object.
            /// @throws std::invalid_argument if the container exceeds mass or volume limits.
            Train &operator += (Container &cont) {
                if (cont.getMass() > this->max_mass - this->sum_mass())
                    throw std::invalid_argument("Too much weight.");
                if (cont.getVolume() > this->max_volume)
                    throw std::invalid_argument("Too big volume.");
                cont_list.push_back(cont);
                return *this;
            }
            /// @brief Operator [] overloading to provide a container by index.
            /// @param index The index of the container.
            /// @return The container at the specified index.
            /// @throws std::out_of_range if index  >= size of train.
            Container operator[] (size_t index) const;
            /// @brief Overloads the input operator to read a Train from a stream.
            /// @param is The input stream.
            /// @param t The train to read into.
            /// @return The updated Train object.
            /// @throws std::invalid_argument if input max_mass or max_volume < 0
            friend Train &operator >> (std::istream &is, Train &t);
            /// @brief Overloads the output operator to write a Train to a stream.
            /// @param os The output stream.
            /// @param c The train to write.
            /// @return The updated output stream.
            friend std::ostream &operator << (std::ostream &os, const Train &c);
            /// @brief Copy assignment operator for the Train class.
            /// @param other The train to copy from.
            /// @return A reference to the current Train object.
            Train &operator=(const Train& other);
            /// @brief Move assignment operator for the Train class.
            /// @param from The train to move from.
            /// @return A reference to the current Train object.
            Train& operator = (Train &&from) noexcept;
            /// @brief Calculates the total mass of the containers in the train.
            /// @return The total mass of all containers.
            double sum_mass() const;
            /// @brief Deletes a container at a specified index.
            /// @param index The index of the container to delete.
            /// @throws std::invalid_argument if index is bigger than train size
            void delete_container(size_t index);
            /// @brief Calculates the center of mass of the train.
            /// @return The center of mass of the containers.
            double m_center();
            /// @brief Minimizes the total number of containers in train.
            void minimize();
            /// @brief Provides the safety of train by dividing containers of danger category
            void safety();
            /// @brief Outputs the train's information to the given output stream.
            /// @param os The output stream to write to.
            /// @return The output stream after writing.
            std::ostream &output(std::ostream &os) const;
            /// @brief Inputs the train's information from the given input stream.
            /// @param is The input stream to read from.
            /// @throws std::invalid_argument if input information is incorrect.
            void input(std::istream &is);
    };
}
#endif