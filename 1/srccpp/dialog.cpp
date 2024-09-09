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
    
    std::string &get_str() {
        std::string res, buffer;
        try
        {
            do
            {
                std::getline(std::cin, buffer);
                res += buffer + '\n';
            } while (buffer.empty() != true);
        }
        catch(const std::exception &e)
        {
            throw e;
        }
        catch(...)
        {
            throw;
        }
        return res;
    }

    int *input_array() {
        
    }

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
            size_t res_len = 0;
            std::string res_yaml = array_to_yaml(arr, size, name);
            std::cout << res_yaml << std::endl;
        }
        catch(...)
        {
            delete[] arr;
            delete[] name;
            throw;
        }
        delete[] arr;
        delete[] name;
        return 0;
    }
}