#include <iostream>
#include "ArrayLib.h"

void testArray(const int* data, int size)
{
    std::cout << "Array: ";

    for (int i = 0; i < size; i++)
        std::cout << data[i] << " ";

    std::cout << std::endl;

    std::cout << "Sum: " << array_sum(data, size) << std::endl;
    std::cout << "Minimum: " << array_min(data, size) << std::endl;
    std::cout << "Maximum: " << array_max(data, size) << std::endl;
    std::cout << "Average: " << array_average(data, size) << std::endl;

    std::cout << "--------------------" << std::endl;
}

int main()
{
    int array1[] = {4, -2, 7, 10, 1};
    int array2[] = {5};
    int array3[] = {-4, -8, -1};
    int array4[] = {0, 0, 0};

    std::cout << "=== ArrayLib tests ===" << std::endl;

    std::cout << "\n1. Normal array:" << std::endl;
    testArray(array1, 5);

    std::cout << "\n2. One element:" << std::endl;
    testArray(array2, 1);

    std::cout << "\n3. Negative numbers:" << std::endl;
    testArray(array3, 3);

    std::cout << "\n4. Zero elements:" << std::endl;
    testArray(array4, 3);

    std::cout << "\nCount of elements greater than 4: "
              << count_greater(array1, 5, 4) << std::endl;

    return 0;
}