#include "MathLib.h"

#include <iostream>
#include <string>

int main(int argc, char* argv[]) {
    int a = 0;
    int b = 0;

    if (argc == 3) {
        try {
            std::size_t usedA = 0;
            std::size_t usedB = 0;
            a = std::stoi(argv[1], &usedA);
            b = std::stoi(argv[2], &usedB);
            if (usedA != std::string(argv[1]).size() ||
                usedB != std::string(argv[2]).size()) {
                std::cerr << "Invalid integer input\n";
                return 1;
            }
        } catch (...) {
            std::cerr << "Invalid integer input\n";
            return 1;
        }
    } else if (argc == 1) {
        std::cout << "Enter two integers: ";
        if (!(std::cin >> a >> b)) {
            std::cerr << "Invalid integer input\n";
            return 1;
        }
    } else {
        std::cerr << "Usage: task1_client [a b]\n";
        return 2;
    }

    std::cout << a << " + " << b << " = " << add(a, b) << '\n';
    return 0;
}
