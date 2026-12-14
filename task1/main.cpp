
#include <iostream>
#include "MathLib.h"

int main()
{
    int a, b;

    std::cout << "Enter two integers: ";
    std::cin >> a >> b;

    std::cout << "Result: " << add(a, b) << std::endl;

    return 0;
}
