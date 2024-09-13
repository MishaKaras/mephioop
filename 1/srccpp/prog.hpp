#ifndef PROG_HPP
#define PROG_HPP
//#include <iostream>
#include <limits>
namespace Prog {
    
    const char *array_to_yaml(const int *, const size_t , const char *, size_t &);
    std::string array_to_yaml(const int *, const size_t , const std::string);
    const char *array_to_yaml(const int *, const size_t , const char *);

    int *yaml_to_array(const std::string , size_t& , std::string &);
    int *yaml_to_array(const char *, size_t& , std::string &);
    int *yaml_to_array(const char *, const size_t, size_t&, std::string &);
}
#endif