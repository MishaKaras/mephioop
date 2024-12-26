#ifndef TABLE_HPP
#define TABLE_HPP
#include <iostream>
#include <string>
#include <memory>
#include <cassert>
#include <iterator>
#include <concepts>
#include <stdexcept>
/**
 * @file table.hpp
 * @brief Implementation of the Table class.
 */
namespace Model {
    using std::string;

    /**
     * @class Table
     * @brief A template class for storing key-value pairs with key access.
     *
     * The class implements a table based on a doubly linked list. Allows you to perform 
     * operations of adding, deleting, searching for items, 
     * as well as checking for the presence of a key.
     *
     * @tparam KeyType The type of key. The key must be copyable and comparable.
     * @tparam ValueType The type of value. The value must be copyable.
     */
    template <typename KeyType, typename ValueType>
    //requires std::copyable<KeyType> && std::equality_comparable<KeyType> && std::copyable<ValueType>
    class Table{
        private:
            /**
             * @struct Node
             * @brief A node in a doubly linked list representing a table element.
             */
            struct Node {
                KeyType key; ///< Key of element
                ValueType value; ///< Value of element
                std::shared_ptr<Node> next; ///< Pointer to the next node
                std::weak_ptr<Node> prev; ///< Pointer to the previous node

                /// @brief Node constructor
                /// @param key Element's key
                /// @param value Element's value
                Node(const KeyType& key, const ValueType& value) noexcept
                    : key(key), value(value), next(nullptr), prev(){}
            };

            std::shared_ptr<Node> _head; ///< Pointer at the first element in table
            std::shared_ptr<Node> _tail; ///< Pointer at the last element in table
            size_t _size; ///< Current amount of nodes in table.
        public:

            /**
             * @class Iterator
             * @brief An iterator for the Table class.
             * 
             * Provides functionality to iterate over the table elements.
             */
            class Iterator {
                private:
                    std::shared_ptr<Node> current; ///< Pointer to the current node in the iteration.
                public:
                    using iterator_category = std::bidirectional_iterator_tag;
                    using difference_type = std::ptrdiff_t;
                    using value_type = std::pair<const KeyType&, ValueType&>;
                    using pointer = value_type*;
                    using reference = value_type&;

                    /// @brief Constructs an iterator pointing to the specified node.
                    /// @param start The node the iterator should point to.
                    explicit Iterator(std::shared_ptr<Node> start) noexcept : current(start) {}

                    /// @brief Get's the node pointed by iterator
                    /// @return Pointer on the node
                    std::shared_ptr<Node> getNode() const {return current; }
                    
                    /// @brief Equality comparison operator.
                    /// @param other The iterator to compare with.
                    /// @return True if both iterators point to the same node, false otherwise.
                    bool operator==(const Iterator& other) const { return current == other.current; }
                    
                    
                    /// @brief Inequality comparison operator.
                    /// @param other The iterator to compare with.
                    /// @return False if both iterators point to the same node, true otherwise.
                    bool operator!=(const Iterator& other) const { return current != other.current; }
                    
                    /// @brief Dereferences the iterator to access the node's data.
                    /// @return A reference to the data of the current node.
                    value_type operator*() {
                        return {current->key, current->value};
                    }

                    // Оператор -> для доступа к членам текущего элемента
                    std::unique_ptr<value_type> operator->() const {
                        return std::make_unique<value_type>(current->key, current->value);
                    }

                    /// @brief Pre-increment operator to move to the next node.
                    /// @return A reference to the updated iterator.
                    Iterator& operator++() {
                        if (current) {
                            current = current->next/*.get()*/;
                        }
                        return *this;
                    }

                    /// @brief Post-increment operator to move to the next node. 
                    /// @return A copy of the iterator before incrementing.
                    Iterator operator++(int) {
                        Iterator temp = *this;
                        if (current) {
                            current = current->next/*.get()*/;
                        }
                        return temp;
                    }


                    /// @brief Pre-decrement operator to move to the previous node.
                    /// @return A reference to the updated iterator.
                    Iterator& operator--() {
                        if (current) {
                            current = current->prev.lock()/*.get()*/;
                        }
                        return *this;
                    }

                    /// @brief Post-decrement operator to move to the previous node.
                    /// @return A copy of the iterator before decrementing. 
                    Iterator operator--(int) {
                        Iterator temp = *this;
                        if (current) {
                            current = current->prev.lock()/*.get()*/;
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

            /**
             * @brief Default constructor.
             * Creates empty table.
             */
            Table() noexcept : _head(nullptr), _tail(nullptr), _size(0) {}
            /**
             * @brief Destructor.
             * Crear table.
             */
            ~Table() { clear(); }

            /// @brief Searching for an element by key.
            /// @param key Element's key to find.
            /// @return Iterator pointed on element with this key.
            /// @throws std::runtime_error if key wasn't found.
            Iterator find(const KeyType& key) {    // Получение элемента по ключу
                auto current = _head;
                while (current) {
                    if (current->key == key) {
                        return Iterator(current);
                    }
                    current = current->next;
                }
                throw std::runtime_error("Key not found in the table.");
            }
            
            /// @brief Checking for the key in the table.
            /// @param key Element's key to check
            /// @return True if key was found, False otherwise
            bool contains(const KeyType& key) const    // Проверка существования ключа
            {
                auto current = _head;
                while (current) {
                    if (current->key == key) {
                        return true;
                    }
                    current = current->next;
                }
                return false;
            }
            
            /// @brief Adding an element to the top of the table.
            /// @param key New element's key
            /// @param value New element's value
            /// @throws std::runtime_error If key is already exists.
            void add(const KeyType& key, const ValueType& value) {
                if (contains(key))
                    throw std::runtime_error("Key already exists in the table.");
                
                // Создаем новый узел
                auto newNode = std::make_shared<Node>(key, value);

                if (!_head) {
                    // Если список пустой
                    _head = _tail = newNode;
                } else {
                    // Добавляем в начало
                    newNode->next = _head;
                    _head->prev = newNode;
                    _head = newNode;
                }
                ++_size;
            }

            /// @brief Adding an element to the end of the table.
            /// @param key New element's key
            /// @param value New element's value
            /// @throws std::runtime_error If key is already exists.
            void push_back(const KeyType& key, const ValueType& value) {
                if (contains(key))
                    throw std::runtime_error("Key already exists in the table.");

                // Создаем новый узел
                auto newNode = std::make_shared<Node>(key, value);

                if (!_head) {
                    // Если список пустой
                    _head = _tail = newNode;
                } else {
                    // Добавляем в конец
                    _tail->next = newNode;
                    newNode->prev = _tail;
                    _tail = newNode;
                }
                ++_size;
            }

            /// @brief Deleting an elemeent by key.
            /// @param key Key of element to delete
            /// @throws std::runtime_error If key wasn't found
            void remove(const KeyType& key) {
                auto it = find(key);
                if (it == end())
                    throw std::runtime_error("Key doesn't exist.");
                erase(it);
            }

            /// @brief Removes element from table pointed by iterator
            /// @param pos Iterator on the element to remove
            /// @return Iterator on the next element
            Iterator erase(Iterator pos) {
                auto node = pos.getNode();
                if (node == nullptr)
                    throw std::invalid_argument("Invalid iterator: cannot erase end()");
                auto prevNode = node->prev.lock();
                auto nextNode = node->next;
                
                //Удаление из начала списка
                if (node == _head) {
                    _head = nextNode;
                    if (_head) 
                        _head->prev.reset();
                    else
                        _tail.reset();
                }
                // Удаление из конца списка
                else if (node == _tail) {
                    _tail = prevNode;
                    if (_tail)
                        _tail->next.reset();
                }
                // Удаление из середины
                else {
                    if (prevNode) {
                        prevNode->next = nextNode;
                    }
                    if (nextNode) {
                        nextNode->prev = prevNode;
                    }
                }
                _size--;

                //Возвращаем итератор на следующий элемент
                return Iterator(nextNode);
            }

            /// @brief Clears the table.
            /// Deletes all elements from the table.
            void clear() { 
                _head.reset();
                _tail.reset();
                _size = 0;
            }

            /// @brief Getting the number of items in the table.
            /// @return Number of items in the table.
            [[nodiscard]] size_t size() const noexcept {return _size; }
            /// @brief Checking if table is empty.
            /// @return True if table is empty, False otherwise.
            [[nodiscard]] bool empty() const noexcept {return _size == 0; }


            

            // Получение итераторов

            /// @brief Returns an iterator to the beginning of the table.
            /// @return An iterator to the first element of the table.
            Iterator begin() const { return Iterator(_head); }
            /// @brief Returns an iterator to the end of the table.
            /// @return An iterator to one past the last element of the table.
            Iterator end() const { return Iterator(nullptr); }
            /// @brief Returns an iterator to the last element of the list.
            /// @return An iterator to the last element of the list.
            Iterator rbegin() const { return Iterator(_tail); }
    };
}
#endif