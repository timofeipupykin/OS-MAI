#include <iostream>
#include <string>
#include "solution.hpp"

int main() {
    std::string line;
    while (std::getline(std::cin, line)) {
        line = toLowerCase(line);
        std::cout << line << std::endl;
    }
    return 0;
}
