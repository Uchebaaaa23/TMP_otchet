
#include "MathLib.h"

int add(int a, int b)
{
    return a + b;
}

int subtract(int a, int b)
{
    return a - b;
}

int multiply(int a, int b)
{
    return a * b;
}

double divide(double a, double b)
{
    if (b == 0)
    {
        return 0;
    }

    return a / b;
}

int int_remainder(int a, int b)
{
    if (b == 0)
    {
        return 0;
    }

    return a % b;
}
