#include <iostream>
#include <windows.h>

using RectangleAreaFunction = double(*)(double, double);
using CircleAreaFunction = double(*)(double);

int main()
{
    HMODULE library = LoadLibraryA("Geometry.dll");

    if (library == nullptr)
    {
        std::cout << "Error: cannot load Geometry.dll" << std::endl;
        return 1;
    }

    RectangleAreaFunction rectangle_area =
        reinterpret_cast<RectangleAreaFunction>(
            GetProcAddress(library, "rectangle_area"));

    CircleAreaFunction circle_area =
        reinterpret_cast<CircleAreaFunction>(
            GetProcAddress(library, "circle_area"));

    if (rectangle_area == nullptr || circle_area == nullptr)
    {
        std::cout << "Error: function not found in Geometry.dll" << std::endl;
        FreeLibrary(library);
        return 1;
    }

    int choice;

    std::cout << "=== Geometry Calculator ===" << std::endl;
    std::cout << "1 - Rectangle area" << std::endl;
    std::cout << "2 - Circle area" << std::endl;
    std::cout << "Choose a figure: ";

    if (!(std::cin >> choice))
    {
        std::cout << "Error: invalid input" << std::endl;
        FreeLibrary(library);
        return 1;
    }

    if (choice == 1)
    {
        double width, height;

        std::cout << "Enter width and height: ";

        if (!(std::cin >> width >> height))
        {
            std::cout << "Error: invalid input" << std::endl;
            FreeLibrary(library);
            return 1;
        }

        if (width < 0 || height < 0)
        {
            std::cout << "Error: dimensions cannot be negative" << std::endl;
        }
        else
        {
            std::cout << "Rectangle area: "
                      << rectangle_area(width, height) << std::endl;
        }
    }
    else if (choice == 2)
    {
        double radius;

        std::cout << "Enter radius: ";

        if (!(std::cin >> radius))
        {
            std::cout << "Error: invalid input" << std::endl;
            FreeLibrary(library);
            return 1;
        }

        if (radius < 0)
        {
            std::cout << "Error: radius cannot be negative" << std::endl;
        }
        else
        {
            std::cout << "Circle area: "
                      << circle_area(radius) << std::endl;
        }
    }
    else
    {
        std::cout << "Wrong choice!" << std::endl;
    }

    FreeLibrary(library);

    return 0;
}