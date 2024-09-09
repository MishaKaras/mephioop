#include <iostream>
#include <string>
#include <limits>
#include <sstream>
#include <cstring>
#include <cmath>
#include "prog.hpp"



namespace Prog {
    size_t len_of_num(int);
    size_t all_len(const int *, size_t , const char *);
    void add_offset(char *, size_t& );


    size_t len_of_num(int elem) {
        size_t ln = 0;
        while (elem > 0) {
            ++ln;
            elem /= 10;
        }
        return ln;
    }

    size_t all_len(const int *arr, size_t arr_len, const char *name) {
        size_t res = strlen(name) + 1;
        for (int i = 0; i < arr_len; ++i)
            res += 4 + len_of_num(arr[i]);
        return res;
    }

    void add_offset(char *str, size_t& ptr) {    // Makes offset in yaml format before integer
        str[ptr] = '\n';
        ptr++;
        str[ptr] = '\t';
        ptr++;
        str[ptr] = '-';
        ptr++;
        str[ptr] = ' ';
        ptr++;
    }

    char *array_to_yaml(const int *arr, size_t arr_len, const char *name, size_t &str_len) {
        char *res = new char[all_len(arr, arr_len, name)];     // Memory allocating
        strcpy(res, name);
        res[strlen(name)] = ':';     // Name of the array added
        str_len = strlen(name)+1;
        for (int i = 0; i < arr_len; ++i) {
            add_offset(res, str_len);
            int elem = arr[i];
            int deg = pow(10, len_of_num(elem) - 1);
            while (elem > 0) {
                int digit = elem / deg;
                res[str_len] = '0' + digit;
                elem %= deg;
                deg /= 10;
                str_len++;
            }
        }
        return res;
    }

    std::string array_to_yaml(const int *arr, size_t arr_len, const char *name) {
        
        std::ostringstream oss;
        oss << name << ":";
        for (int i = 0; i < arr_len; ++i)
            oss << "\n\t- " << arr[i];
        std::string str(oss.str());
        return str;
    }

    int *yaml_to_array(const char *str, const size_t str_len) {
        
    }
    
}