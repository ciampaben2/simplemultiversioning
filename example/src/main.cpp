#include <vector>
#include <iostream>
#include <cstdint>

#include "../include/smv_math.hpp"

int main() {
    static constexpr std::size_t SIZE = 10;
    std::vector<float> a(SIZE);
    std::vector<float> b(SIZE);

    for (std::size_t i = 0; i < SIZE; i++) {
        a[i] = i;
        b[i] = SIZE - i;
    }
                
    math::add(a, b);

    for (float i : a) {
        std::cout << i << '\n';
    }

    return 0;
}