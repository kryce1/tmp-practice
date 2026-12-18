#include "Geometry.h"

#include <cmath>
#include <limits>

double rectangle_area(double width, double height) {
    if (!std::isfinite(width) || !std::isfinite(height) ||
        width < 0.0 || height < 0.0) {
        return std::numeric_limits<double>::quiet_NaN();
    }
    return width * height;
}

double circle_area(double radius) {
    if (!std::isfinite(radius) || radius < 0.0) {
        return std::numeric_limits<double>::quiet_NaN();
    }
    constexpr double pi = 3.14159265358979323846;
    return pi * radius * radius;
}
