#include "ArrayLib.h"

#include <cmath>
#include <iostream>
#include <vector>

void printResults(const std::vector<int>& values) {
    const int size = static_cast<int>(values.size());
    std::cout << "Data:";
    for (const int value : values) {
        std::cout << ' ' << value;
    }
    std::cout << '\n';
    std::cout << "Sum: " << array_sum(values.data(), size) << '\n';
    std::cout << "Min: " << array_min(values.data(), size) << '\n';
    std::cout << "Max: " << array_max(values.data(), size) << '\n';
    std::cout << "Average: " << array_average(values.data(), size) << '\n';
    std::cout << "Greater than 3: "
              << count_greater(values.data(), size, 3) << "\n\n";
}

int main() {
    const std::vector<std::vector<int>> testData{
        {4, -2, 7, 10, 1},
        {5},
        {-4, -8, -1},
        {0, 0, 0}
    };

    for (const auto& values : testData) {
        printResults(values);
    }

    if (array_sum(nullptr, 0) != 0 ||
        array_min(nullptr, 0) != 0 ||
        array_max(nullptr, 0) != 0 ||
        !std::isnan(array_average(nullptr, 0)) ||
        count_greater(nullptr, 0, 1) != 0) {
        std::cerr << "Invalid input checks failed\n";
        return 1;
    }
    return 0;
}
