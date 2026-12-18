#include "Statistics.h"

#include <limits>

int stats_sum(const int* data, int size) {
    if (data == nullptr || size <= 0) {
        return 0;
    }
    int result = 0;
    for (int i = 0; i < size; ++i) {
        result += data[i];
    }
    return result;
}

double stats_average(const int* data, int size) {
    if (data == nullptr || size <= 0) {
        return std::numeric_limits<double>::quiet_NaN();
    }
    return static_cast<double>(stats_sum(data, size)) / size;
}

int stats_count_positive(const int* data, int size) {
    if (data == nullptr || size <= 0) {
        return 0;
    }
    int result = 0;
    for (int i = 0; i < size; ++i) {
        if (data[i] > 0) {
            ++result;
        }
    }
    return result;
}

int stats_count_negative(const int* data, int size) {
    if (data == nullptr || size <= 0) {
        return 0;
    }
    int result = 0;
    for (int i = 0; i < size; ++i) {
        if (data[i] < 0) {
            ++result;
        }
    }
    return result;
}

const char* stats_version() {
    return "Statistics DLL version 1.0";
}
