#include "ArrayLib.h"

int array_sum(const int* data, int size)
{
    if (data == nullptr || size <= 0)
        return 0;

    int sum = 0;

    for (int i = 0; i < size; i++)
        sum += data[i];

    return sum;
}

int array_min(const int* data, int size)
{
    if (data == nullptr || size <= 0)
        return 0;

    int minimum = data[0];

    for (int i = 1; i < size; i++)
    {
        if (data[i] < minimum)
            minimum = data[i];
    }

    return minimum;
}

int array_max(const int* data, int size)
{
    if (data == nullptr || size <= 0)
        return 0;

    int maximum = data[0];

    for (int i = 1; i < size; i++)
    {
        if (data[i] > maximum)
            maximum = data[i];
    }

    return maximum;
}

double array_average(const int* data, int size)
{
    if (data == nullptr || size <= 0)
        return 0;

    return static_cast<double>(array_sum(data, size)) / size;
}

int count_greater(const int* data, int size, int value)
{
    if (data == nullptr || size <= 0)
        return 0;

    int count = 0;

    for (int i = 0; i < size; i++)
    {
        if (data[i] > value)
            count++;
    }

    return count;
}