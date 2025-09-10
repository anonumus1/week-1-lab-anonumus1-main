#include "utils.h"
#include <cassert>
#include <vector>
#include <iostream>

int main() {
    std::vector<int> v{1, 2, 3};
    int s = sum_vector(v);
    assert(s == 6 && "sum_vector should return 6");

    std::cout << "All tests passed!\n";
    return 0;
}
