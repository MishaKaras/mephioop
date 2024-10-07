#include <iostream>
#include <limits>
#include <string>

namespace Prog2 {
    void process_error(std::istream& in) {
        if (in.bad())
            throw std::runtime_error("Bad stream");
        if (in.eof())
            throw std::runtime_error("EOF");
        if (in.fail()) {
            in.clear();
            in.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
    }

    int getint(std::istream& in, int min = std::numeric_limits<int>::lowest(), int max = std::numeric_limits<int>::max()) {
        int res;
        in >> res;
        while(!in.good() || res < min || res > max) {
            process_error(in);
            std::cout << "You are wrong; repeat please: ";
            in >> res;
        }
        in.ignore();
        return res;
    }

    double getdouble(std::istream& in) {
        double res;
        in >> res;
        while(!in.good()) {
            process_error(in);
            std::cout << "You are wrong; repeat please: ";
            in >> res;
        }
        in.ignore();
        return res;
    }

    std::string readline(std::istream& in) {
        std::string res;
        std::getline(in, res);
        while(!in.good()) {
            process_error(in);
            std::cout << "You are wrong; repeat please: ";
            std::getline(in, res);
        }
        return res;
    }

    std::string trim(const std::string& str) {
        auto first = str.find_first_not_of(" \t");
        auto last = str.find_last_not_of(" \t");
        if (first == str.npos)
            return "";
        return str.substr(first, last - first + 1);
    }

}