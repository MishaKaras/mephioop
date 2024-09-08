#include <iostream>

#include "prog.hpp"

namespace Prog {
    int dialog();

    int main(int argc, char const *argv[])
    {
        /* code */
        return 0;
    }

    int dialog() {
        char *msgs[] = {"0) Quit;", \
        "1) Array to yaml;", \
        "2) Yaml to array."};

        std::cout << "----------------" << std::endl;
        for (int i = 0; i < 3; ++i)
            std::cout << msgs[i] << std::endl;
        std::cout << "----------------\n" << std::endl;
        std::cout << "Введите значение: ";
        int res = -1;
        try
        {
            res = get_int(0, 2);
        }
        catch(const std::exception& e)
        {
            std::cerr << e.what() << '\n';
            return -1;
        }
        return res;
    }
}