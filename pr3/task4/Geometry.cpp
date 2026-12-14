#include "Geometry.h"

double rectangle_area(double width, double height)
{
    if (width < 0 || height < 0)
        return -1;

    return width * height;
}

double circle_area(double radius)
{
    if (radius < 0)
        return -1;

    const double PI = 3.14159265358979323846;

    return PI * radius * radius;
}