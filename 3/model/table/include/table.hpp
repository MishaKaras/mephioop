#ifndef TABLE_HPP
#define TABLE_HPP
#include <iostream>
//#include <unordered_map>
#include <string>
#include <memory>
#include <stdexcept>
//#include "model/unit/include/unit.hpp"
namespace Model {
    using std::string;
    template <typename KeyType, typename ValueType>
    class Table{
        private:

            struct Node {
                KeyType key;
                std::shared_ptr<ValueType> value;
                std::shared_ptr<Node> next;

                Node(const KeyType& key, const std::shared_ptr<ValueType>& value)
                    : key(key), value(value), next(nullptr) {}
            };

            std::shared_ptr<Node> _head;
            size_t _size;
        public:
            Table() : _head(nullptr), _size(0) {}
            ~Table() { clear(); }

            [[nodiscard]] std::shared_ptr<ValueType> get(const KeyType& key) const {    // Получение элемента по ключу
                auto current = _head;
                while (current) {
                    if (current->key == key) {
                        return current->value;
                    }
                    current = current->next;
                }
                throw std::runtime_error("Key not found in the table.");
            }
            
            bool contains(const KeyType& key) const    // Проверка существования ключа
            {
                auto current = _head;
                while (current) {
                    if (current->_head == key) {
                        return true;
                    }
                }
                return false;
            }
            
            void add(const KeyType& key, const std::shared_ptr<ValueType>& value) {
                
            }

            void remove(const KeyType& key);
            

            void clear() { 
                _head = nullptr;
                _size = 0;
            }

            [[nodiscard]] size_t getSize() const {return _size; }
    };
}
#endif