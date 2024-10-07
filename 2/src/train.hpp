#include <iostream>
#include <string>

#include "container.hpp"

namespace Prog2 {
    class Train {
        private:
            size_t length;
            size_t curr_cnt;
            Container *vector;
            double max_mass;
            double max_volume;
        public:
            Train();
            Train(size_t length, double max_mass, double max_volume);
            ~Train();

            friend void operator += (Train &dest, const Container &cont);
            Container& operator[] (size_t index);
            
            double sum_mass();
            void delete_container(size_t index);
            double m_center();
            std::ostream &Train::output(std::ostream &os);
    };
}