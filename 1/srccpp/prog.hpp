#ifndef PROG_HPP
#define PROG_HPP
//#include <iostream>
#include <limits>
namespace Prog {
    
    char *array_to_yaml(const int *, size_t , const char *, size_t &);
    std::string array_to_yaml(const int *, size_t , const char *);
}
#endif