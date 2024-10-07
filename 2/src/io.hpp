#ifndef IO_HPP
#define IO_HPP
#include <iostream>
#include <limits>
#include <string>
namespace Prog2 {
    void process_error(std::istream& in);
    int getint(std::istream& in, int min = std::numeric_limits<int>::lowest(), int max = std::numeric_limits<int>::max());
    double getdouble(std::istream& in);
    std::string readline(std::istream& in);
    std::string trim(const std::string& str);
}
#endif