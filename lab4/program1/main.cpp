#include <iostream>
#include "contract.hpp"

int main() {
    while (true) {
        int cmd;
        std::cin >> cmd;

        if (cmd == 1) {
            std::cout << "Write x for E(x): ";
            int x;
            std::cin >> x;
            std::cout << E(x) << std::endl;
        }
        else if (cmd == 2) {
            std::cout << "Write a, b for Square(a, b): ";
            float a, b;
            std::cin >> a >> b;
            std::cout << Square(a, b) << std::endl;
        }
        else if (cmd == 3) {
           break;
        }
    }
}
