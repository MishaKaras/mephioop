/**
 * @file list.hpp
 * @brief Declaration and implementation of the List class template.
 * 
 * This file contains the definition of a templated List class representing a 
 * doubly linked list, including its nodes and iterators, as well as methods 
 * for list manipulation.
 */

#ifndef LIST_HPP
#define LIST_HPP

#include <iostream>

namespace Prog2 {
    /**
     * @class List
     * @brief A templated doubly linked list class.
     * 
     * The List class provides a doubly linked list implementation with 
     * iterators to traverse and manipulate elements.
     * 
     * @tparam T The type of elements stored in the list.
     */
    template <class T>
    class List {
        private:
            /**
             * @struct Node
             * @brief A node in the doubly linked list.
             * 
             * Each node contains data of type T and pointers to the previous 
             * and next nodes in the list.
             */
            struct Node {
                T _data; ///< Data stored in the node.
                Node *_prev; ///< Pointer to the previous node.
                Node *_next; ///< Pointer to the next node.
                ///@brief Constructs a new node with the given data.
                ///@param value Data to initialize the node with.
                explicit Node(T &value) : _data(value), _prev(nullptr), _next(nullptr) {}
            };

            Node *_head; ///< Pointer to the first node in the list.
            Node *_tail; ///< Pointer to the last node in the list.
            size_t _size; ///< The number of elements in the list.

        public:
            /**
             * @class Iterator
             * @brief An iterator for the List class.
             * 
             * Provides functionality to iterate over the list elements.
             */
            class Iterator {
                private:
                    Node *_current; ///< Pointer to the current node in the iteration.
                public:
                    /// @brief Constructs an iterator pointing to the specified node.
                    /// @param node The node the iterator should point to.
                    explicit Iterator(Node *node) : _current(node) {}
                    /// @brief Dereferences the iterator to access the node's data.
                    /// @return A reference to the data of the current node.
                    T& operator*() {
                        return _current->_data;
                    }
                    /// @brief Pre-increment operator to move to the next node.
                    /// @return A reference to the updated iterator.
                    Iterator& operator++() {
                        if (_current)
                            _current = _current->_next;
                        return *this;
                    }
                    /// @brief Post-increment operator to move to the next node.
                    /// @return A copy of the iterator before incrementing.
                    Iterator operator++(int) {
                        Iterator temp = *this;
                        if (_current)
                            _current = _current->_next;
                        return temp;
                    }
                    /// @brief Pre-decrement operator to move to the previous node.
                    /// @return A reference to the updated iterator.
                    Iterator& operator--() {
                        if (_current)
                            _current = _current->_prev;
                        return *this;
                    }
                    /// @brief  Post-decrement operator to move to the previous node.
                    /// @return A copy of the iterator before decrementing.
                    Iterator operator--(int) {
                        Iterator temp = *this;
                        if (_current)
                            _current = _current->_prev;
                        return temp;
                    }
                    /// @brief Inequality comparison operator.
                    /// @param other The iterator to compare with.
                    /// @return False if both iterators point to the same node, true otherwise.
                    bool operator!=(const Iterator &other) const {
                        return _current != other._current;
                    }
                    /// @brief Equality comparison operator.
                    /// @param other The iterator to compare with.
                    /// @return True if both iterators point to the same node, false otherwise.
                    bool operator==(const Iterator &other) const {
                        return _current == other._current;
                    }
                    /// @brief Operator to move to few nodes forward.
                    /// @param n Number of nodes to move.
                    /// @return A reference to the updated iterator.
                    Iterator& operator+=(int n) {
                        for (int i = 0; i < n; ++i) {
                            if (_current)
                                _current = _current->_next;
                            else
                                _current = nullptr;
                        }
                        return *this;
                    }
                    /// @brief Operator to move to few nodes back.
                    /// @param n Number of nodes to move.
                    /// @return A reference to the updated iterator.
                    Iterator& operator-=(int n) {
                        for (size_t i = 0; i < n; ++i) {
                            if (_current)
                                _current = _current->_prev;
                            else
                                _current = nullptr;
                        }
                        return *this;
                    }
                    /// @brief Operator to make new iterator, moved to few nodes forward from current iterator.
                    /// @param n Number of nodes to move.
                    /// @return New iterator.
                    Iterator operator+(int n) {
                        Iterator temp = *this;
                        for (size_t i = 0; i < n; i++)
                        {
                            if (temp._current)
                                temp._current = temp._current->_next;
                            else
                                return nullptr;
                        }
                        return temp;
                    }
                    /// @brief Operator to make new iterator, moved to few nodes back from current iterator.
                    /// @param n Number of nodes to move.
                    /// @return New iterator.
                    Iterator operator-(int n) {
                        Iterator temp = *this;
                        for (size_t i = 0; i < n; i++)
                        {
                            if (temp._current)
                                temp._current = temp._current->_prev;
                            else
                                return nullptr;
                        }
                        return temp;
                    }
                    /// @brief Returns the distance between two iterators.
                    /// @param other Iterator to compare.
                    /// @return Distance between iterators.
                    size_t operator-(const Iterator &other) {
                        Iterator temp = *this;
                        size_t res = 0;
                        while (temp._current)
                        {
                            if (temp == other)
                                return res;
                            res++;
                            temp._current = temp._current->_next;
                        }
                        temp = *this;
                        res = 0;
                        while (temp._current)
                        {
                            if (temp == other)
                                return res;
                            res--;
                            temp._current = temp._current->_prev;
                        }
                    }
                    /// @brief Operator < overloading to compare iterators.
                    /// @param other Iterator to compare.
                    /// @return True if this iterator is less then other, false otherwise.
                    bool operator<(const Iterator &other) {
                        if ((*this) - other < 0)
                            return true;
                        return false;
                    }
                    /// @brief Operator <= overloading to compare iterators.
                    /// @param other Iterator to compare.
                    /// @return True if this iterator is less then other or equal, false otherwise.
                    bool operator<=(const Iterator &other) {
                        if ((*this) - other <= 0)
                            return true;
                        return false;
                    }
                    /// @brief Operator > overloading to compare iterators.
                    /// @param other Iterator to compare.
                    /// @return True if this iterator is bigger then other, false otherwise.
                    bool operator>(const Iterator &other) {
                        if ((*this) - other > 0)
                            return true;
                        return false;
                    }
                    /// @brief Operator >= overloading to compare iterators.
                    /// @param other Iterator to compare.
                    /// @return True if this iterator is bigger then other or equal, false otherwise.
                    bool operator>=(const Iterator &other) {
                        if ((*this) - other >= 0)
                            return true;
                        return false;
                    }
            };
            /// @brief Constructs an empty list.
            List() : _head(nullptr), _tail(nullptr), _size(0) {};
            /// @brief Destructor that cleans up the list.
            ~List();
            /// @brief Removes all elements from the list.
            void clean();
            /// @brief Adds an element to the end of the list.
            /// @param value The value to add to the list. 
            void push_back(T &value);
            /// @brief Returns the number of elements in the list.
            /// @return The size of the list.
            size_t size() const {return _size; };
            /// @brief Removes an element at a specified index.
            /// @param index index The index of the element to remove.
            void erase(size_t index);
            /// @brief Inserts an element at a specified index.
            /// @param value The value to insert.
            /// @param index The index at which to insert the value.
            /// @throws std::invalid_argument if the index is out of bounds. 
            void insert(T &value, size_t index);
            /// @brief Assignment operator for the List class.
            /// @param other The list to copy from.
            /// @return A reference to the current list.
            List<T> &operator=(const List<T>& other);
            /// @brief Finds an iterator pointing to the element at the specified index.
            /// @param index The index of the element.
            /// @return An iterator to the element at the specified index.
            Iterator find(size_t index) const;
            /// @brief Returns an iterator to the beginning of the list.
            /// @return An iterator to the first element of the list.
            Iterator begin() const;
            /// @brief Returns an iterator to the end of the list.
            /// @return An iterator to one past the last element of the list.
            Iterator end() const;
    };

    template <class T>
    List<T>::Iterator List<T>::begin() const {
        return Iterator(_head);
    }

    template <class T>
    List<T>::Iterator List<T>::end() const {
        return Iterator(nullptr);
    }

    template <typename T>
    void List<T>::push_back(T &value) {
        Node *newN_ptr = new Node(value);
        if (_head == nullptr)
            _head = _tail = newN_ptr;
        else {
            _tail->_next = newN_ptr;
            newN_ptr->_prev = _tail;
            _tail = newN_ptr;
        }
        _size++;
    }

    template <typename T>
    List<T>::~List() {
        clean();
    }

    template <typename T>
    void List<T>::clean() {
        while(_head) {
            Node *ptr = _head;
            _head = _head->_next;
            delete ptr;
            --_size;
        }
        _head = nullptr;
        _tail = nullptr;
    }

    template <class T>
    List<T>::Iterator List<T>::find(size_t index) const {
        auto it = begin();
        it += index;
        return it;
    }

    template <typename T>
    void List<T>::erase(size_t index) {
        Node *ptr = _head;
        for (size_t i = 0; i < index; i++)
            ptr = ptr->_next;

        if (ptr->_prev != nullptr)
            (ptr->_prev)->_next = ptr->_next;
        if (ptr->_next != nullptr)
            (ptr->_next)->_prev = ptr->_prev;
        
        if (ptr == _head)
            _head = _head->_next;
        if (ptr == _tail)
            _tail = _tail->_prev;
        ptr->_next = nullptr;
        ptr->_prev = nullptr;
        delete ptr;
        --_size;
    }

    template <typename T>
    void List<T>::insert(T &value, size_t index) {
        if (index >= _size)
            throw std::invalid_argument("Index out of bounds.\n");
        Node *ptr = _head;
        for (size_t i = 0; i < index; i++)
            ptr = ptr->_next;
        Node *ins = new Node(value);
        ins->_next = ptr;
        ins->_prev = ptr->_prev;
        if (ptr->_prev != nullptr)
            (ptr->_prev)->_next = ins;
        else
            _head = ins;
        ptr->_prev = ins;
        _size++;
    }

    template <typename T>
    List<T> &List<T>::operator=(const List<T>& other) {
        clean();
        Node *ptr = other._head;
        for (size_t i = 0; i < other._size; i++)
        {
            push_back(ptr->_data);
            ptr = ptr->_next;
        }
        _size = other._size;
        return *this;
    }
}
#endif