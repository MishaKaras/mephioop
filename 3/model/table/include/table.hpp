#ifndef TABLE_HPP
#define TABLE_HPP
#include <iostream>
#include <unordered_map>
#include <string>
#include "model/unit/include/unit.hpp"
namespace Model {
    using std::string;
    //template <typename T>
    class Table{
        private:
            std::unordered_map< string, std::shared_ptr<Unit> > _key_space;
            size_t _size;
        public:
            Table() : _size(0) {}
            [[nodiscard]] std::shared_ptr<Unit> getUnit(string name);
            [[nodiscard]] const std::shared_ptr<Unit> getUnit(string name) const;
            void addUnit(string name, std::shared_ptr<Unit>);
            void deleteUnit(string name);
            void joinUnits(string first_name, string second_name);
            
            [[nodiscard]] size_t getSize() const {return _size; }
    };
}
#endif