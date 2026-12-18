#pragma once

#ifdef _WIN32
#ifdef GEOMETRY_EXPORTS
#define GEOMETRY_API __declspec(dllexport)
#else
#define GEOMETRY_API __declspec(dllimport)
#endif
#else
#define GEOMETRY_API
#endif

extern "C" GEOMETRY_API double rectangle_area(double width, double height);
extern "C" GEOMETRY_API double circle_area(double radius);
