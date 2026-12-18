#include "MathLib.h"

#include <iostream>

int main() {
    while (true) {
        std::cout << "1 - Add\n"
                  << "2 - Subtract\n"
                  << "3 - Multiply\n"
                  << "4 - Divide\n"
                  << "5 - Remainder\n"
                  << "0 - Exit\n"
                  << "Choice: ";

        int choice = 0;
        if (!(std::cin >> choice)) {
            std::cerr << "Invalid choice\n";
            return 1;
        }
        if (choice == 0) {
            return 0;
        }
        if (choice < 1 || choice > 5) {
            std::cerr << "Unknown operation\n";
            continue;
        }

        double first = 0.0;
        double second = 0.0;
        std::cout << "Enter two numbers: ";
        if (!(std::cin >> first >> second)) {
            std::cerr << "Invalid number\n";
            return 1;
        }

        switch (choice) {
            case 1:
                std::cout << "Result: " << add(static_cast<int>(first),
                                                static_cast<int>(second)) << '\n';
                break;
            case 2:
                std::cout << "Result: " << subtract(static_cast<int>(first),
                                                    static_cast<int>(second)) << '\n';
                break;
            case 3:
                std::cout << "Result: " << multiply(static_cast<int>(first),
                                                    static_cast<int>(second)) << '\n';
                break;
            case 4: {
                const double result = divide(first, second);
                if (result != result) {
                    std::cerr << "Division by zero\n";
                } else {
                    std::cout << "Result: " << result << '\n';
                }
                break;
            }
            case 5:
                if (static_cast<int>(second) == 0) {
                    std::cerr << "Division by zero\n";
                } else {
                    std::cout << "Result: " << integer_remainder(
                        static_cast<int>(first), static_cast<int>(second)) << '\n';
                }
                break;
        }
    }
}
