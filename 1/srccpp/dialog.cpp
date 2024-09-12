#include <iostream>
#include <cstring>
#include <string>
#include <limits>

#include "prog.hpp"
using namespace Prog;

namespace Dialog {
    
    int get_int(int min = std::numeric_limits<int>::lowest(), int max = std::numeric_limits<int>::max()) {
        int num;
        while (true) {
            std::cin >> num;
            if(std::cin.eof()) // обнаружен конец файла
                throw std::runtime_error("EOF");
            else if(std::cin.bad()) // обнаружена невосстановимая ошибка входного потока
                throw std::runtime_error(std::string("Failed to read number: ") + strerror(errno));
            // прочие ошибки (неправильный формат ввода) либо число не входит в заданный диапазон
            else if(std::cin.fail() || num < min || num > max) {
                std::cin.clear(); // очищаем флаги состояния потока
                // игнорируем все символы до конца строки
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                std::cout << "You are wrong; repeat please!" << std::endl;
            }
            else
                break;
        }
        return num;
    }
    
    std::string get_str() {
        std::string res, buffer;
        while (std::getline(std::cin, buffer) && !buffer.empty())
            res += buffer + "\n";
        
        if(std::cin.eof()) // обнаружен конец файла
            throw std::runtime_error("EOF");
        else if(std::cin.bad()) // обнаружена невосстановимая ошибка входного потока
            throw std::runtime_error(std::string("Failed to read string: ") + strerror(errno));

        return res;
    }

    int overload_type() {
        int res;
        std::cout << ">>>>>>>>>>>>>>\n";
        char *msgs[] = {"1) std::string;", \
        "2) char* null-terminated;", \
        "3) char* + size_t."};
        for (int i = 0; i < 3; ++i)
            std::cout << msgs[i] << std::endl;
        std::cout << ">>>>>>>>>>>>>>\n" << std::endl;
        std::cout << "Enter the overload type: " << std::endl;
        int res = get_int(1, 3);
        return res;
    }

    int D_arr_to_yaml() {
        int *arr;
        std::string name;
        std::cout << "Enter the array name: ";
        std::getline(std::cin, name);
        if(std::cin.eof()) {// обнаружен конец файла
            throw std::runtime_error("EOF");
        try
        {
            std::cout << "Enter the number of integers: ";
            int size = get_int(1);
            arr = new int[size];
            std::cout << "Enter items of array (integers): ";
            for (int i = 0; i < size; ++i)
                arr[i] = get_int();
            size_t res_len = 0;
            int type = overload_type();
            switch (type)
            {
                case 1:
                {
                    std::string res_1 = array_to_yaml(arr, size, name);
                    std::cout << res_1 << std::endl;
                }
                    break;
                case 2:
                    const char *res_2 = array_to_yaml(arr, size, name.c_str());
                    std::cout << res_2 << std::endl;
                    delete[] res_2;
                    break;
                case 3:
                    const char *res_3 = array_to_yaml(arr, size, name.c_str(), res_len);
                    for (int i = 0; i < res_len; ++i)
                        std::cout << res_3[i];
                    delete[] res_3;
                    break;
            }
        }
        catch(...)
        {
            delete[] arr;
            throw;
        }
        delete[] arr;
        return 0;
    }
}