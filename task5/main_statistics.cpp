#include <iostream>
#include <windows.h>

using StatsSumFunction = int(*)(const int*, int);
using StatsAverageFunction = double(*)(const int*, int);
using StatsCountFunction = int(*)(const int*, int);
using StatsVersionFunction = const char*(*)();

int main()
{
    HMODULE library = LoadLibraryA("Statistics.dll");

    if (library == nullptr)
    {
        std::cout << "Error: cannot load Statistics.dll" << std::endl;
        return 1;
    }

    StatsSumFunction stats_sum =
        reinterpret_cast<StatsSumFunction>(
            GetProcAddress(library, "stats_sum"));

    StatsAverageFunction stats_average =
        reinterpret_cast<StatsAverageFunction>(
            GetProcAddress(library, "stats_average"));

    StatsCountFunction stats_count_positive =
        reinterpret_cast<StatsCountFunction>(
            GetProcAddress(library, "stats_count_positive"));

    StatsCountFunction stats_count_negative =
        reinterpret_cast<StatsCountFunction>(
            GetProcAddress(library, "stats_count_negative"));

    StatsVersionFunction stats_version =
        reinterpret_cast<StatsVersionFunction>(
            GetProcAddress(library, "stats_version"));

    if (stats_sum == nullptr ||
        stats_average == nullptr ||
        stats_count_positive == nullptr ||
        stats_count_negative == nullptr ||
        stats_version == nullptr)
    {
        std::cout << "Error: function not found in Statistics.dll"
                  << std::endl;

        FreeLibrary(library);
        return 1;
    }

    int values[] = {
        12, -4, 0, 7, -9,
        15, 3, -1, 8, 0
    };

    int size = sizeof(values) / sizeof(values[0]);

    std::cout << "=== Statistics DLL ===" << std::endl;

    std::cout << "Array: ";

    for (int i = 0; i < size; i++)
        std::cout << values[i] << " ";

    std::cout << std::endl;

    std::cout << "Sum: "
              << stats_sum(values, size) << std::endl;

    std::cout << "Average: "
              << stats_average(values, size) << std::endl;

    std::cout << "Positive numbers: "
              << stats_count_positive(values, size) << std::endl;

    std::cout << "Negative numbers: "
              << stats_count_negative(values, size) << std::endl;

    std::cout << "Version: "
              << stats_version() << std::endl;

    FreeLibrary(library);

    return 0;
}