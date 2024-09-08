#ifndef PROG_HPP
#define PROG_HPP

namespace Prog {
    int get_int(int min = std::numeric_limits<int>::lowest(), int max = std::numeric_limits<int>::max());
    char *array_to_yaml(const int *, size_t , const char *, size_t &);
    std::string array_to_yaml(const int *, size_t , const char *);
}
#endif