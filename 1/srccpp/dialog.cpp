#include <iostream>

#include "prog.hpp"

namespace Prog {
    int D_arr_to_yaml() {
        int *arr;
        char *name;
        try
        {
            std::cout << "Enter the array name: ";
            std::cin >> name;
            if(std::cin.eof()) // обнаружен конец файла
                throw std::runtime_error("EOF");
            
            std::cout << "Enter the number of integers: ";
            int size = get_int(0);
            arr = new int[size];
            std::cout << "Enter items of array (integers): ";
            for (int i = 0; i < size; ++i)
                arr[i] = get_int();
            

        }
        catch(...)
        {
            delete[] arr;
            throw;
        }
        
        

    }
}