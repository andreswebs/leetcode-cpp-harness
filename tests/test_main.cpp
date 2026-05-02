#include <iostream>
#include "test_runner.hpp"

int main() {
    int failures = run_all_tests();
    if (failures != 0) {
        std::cerr << failures << " test(s) failed\n";
        return 1;
    }
    std::cout << "all tests passed\n";
    return 0;
}
