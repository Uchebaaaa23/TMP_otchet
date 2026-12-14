#include <iostream>
#include "MathLib.h"

int main()
{
    int choice;

    do
    {
        std::cout << "\n=== Calculator ===" << std::endl;
        std::cout << "1 - Addition" << std::endl;
        std::cout << "2 - Subtraction" << std::endl;
        std::cout << "3 - Multiplication" << std::endl;
        std::cout << "4 - Division" << std::endl;
        std::cout << "5 - Remainder" << std::endl;
        std::cout << "0 - Exit" << std::endl;
        std::cout << "Choose an operation: ";

        std::cin >> choice;

        if (choice == 0)
        {
            break;
        }

        if (choice < 1 || choice > 5)
        {
            std::cout << "Wrong operation!" << std::endl;
            continue;
        }

        if (choice == 4)
        {
            double a, b;

            std::cout << "Enter two numbers: ";
            std::cin >> a >> b;

            if (b == 0)
            {
                std::cout << "Error: division by zero!" << std::endl;
            }
            else
            {
                std::cout << "Result: " << divide(a, b) << std::endl;
            }
        }
        else
        {
            int a, b;

            std::cout << "Enter two integers: ";
            std::cin >> a >> b;

            switch (choice)
            {
                case 1:
                    std::cout << "Result: " << add(a, b) << std::endl;
                    break;

                case 2:
                    std::cout << "Result: " << subtract(a, b) << std::endl;
                    break;

                case 3:
                    std::cout << "Result: " << multiply(a, b) << std::endl;
                    break;

                case 5:
                    if (b == 0)
                    {
                        std::cout << "Error: division by zero!" << std::endl;
                    }
                    else
                    {
                        std::cout << "Result: "
                                  << int_remainder(a, b) << std::endl;
                    }
                    break;
            }
        }

    } while (choice != 0);

    return 0;
}
