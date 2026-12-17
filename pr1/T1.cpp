
#include <iostream>
#include <limits>

// 1.2. Определение знака числа
void printSign(int value) {
    if (value < 0) {
        std::cout << "Negative\n";
    } else if (value == 0) {
        std::cout << "Zero\n";
    } else {
        std::cout << "Positive\n";
    }
}

// 1.3. Определение типа символа
void describeCharacter(char symbol) {
    if (symbol >= '0' && symbol <= '9') {
        std::cout << "Digit\n";
    } else if (symbol == '+') {
        std::cout << "Plus sign\n";
    } else if (symbol == '-') {
        std::cout << "Minus sign\n";
    } else {
        std::cout << "Other character\n";
    }
}

int main() {
    // 1.1. Ввод, вывод и сравнение двух чисел
    int a = 0;
    int b = 0;

    std::cout << "Enter two integers: ";

    if (!(std::cin >> a >> b)) {
        std::cerr << "Input error\n";
        return 1;
    }

    long long sum = static_cast<long long>(a) + b;

    std::cout << "First number: " << a << '\n';
    std::cout << "Second number: " << b << '\n';
    std::cout << "Sum: " << sum << '\n';

    if (a < b) {
        std::cout << "The first number is smaller\n";
    } else if (a > b) {
        std::cout << "The first number is greater\n";
    } else {
        std::cout << "The numbers are equal\n";
    }

    // 1.2. Проверка знака числа
    printSign(-5);
    printSign(0);
    printSign(12);

    // 1.3. Проверка символов
    describeCharacter('7');
    describeCharacter('+');
    describeCharacter('-');
    describeCharacter('a');

    // 1.5. Работа с циклом for
    int count = 0;

    std::cout << "Number of elements: ";

    if (!(std::cin >> count) || count < 0) {
        std::cerr << "Invalid element count\n";
        return 1;
    }

    long long sumLoop = 0;
    int negativeCount = 0;
    int zeroCount = 0;

    for (int i = 0; i < count; ++i) {
        int value = 0;

        if (!(std::cin >> value)) {
            std::cerr << "Invalid element\n";
            return 1;
        }

        sumLoop += value;

        if (value < 0) {
            ++negativeCount;
        }

        if (value == 0) {
            ++zeroCount;
        }
    }

    std::cout << "Sum: " << sumLoop << '\n';
    std::cout << "Negative elements: "
              << negativeCount << '\n';
    std::cout << "Zero elements: "
              << zeroCount << '\n';

    // 1.6. Работа с циклом while
    std::cout << "Enter values until 0:\n";

    long long sumUntilZero = 0;

    while (true) {
        int value = 0;

        if (!(std::cin >> value)) {
            std::cerr << "Input error before terminating zero\n";
            return 1;
        }

        if (value == 0) {
            break;
        }

        sumUntilZero += value;
    }

    std::cout << "Sum: " << sumUntilZero << '\n';

    // 1.8. Границы целочисленного типа
    std::cout << "int minimum: "
              << std::numeric_limits<int>::min() << '\n';

    std::cout << "int maximum: "
              << std::numeric_limits<int>::max() << '\n';

    if constexpr (
        std::numeric_limits<long long>::digits >
        std::numeric_limits<int>::digits
    ) {
        int maximum = std::numeric_limits<int>::max();

        long long result =
            static_cast<long long>(maximum) + 1;

        std::cout << "int maximum plus one: "
                  << result << '\n';
    } else {
        std::cout << "long long is not wider than int\n";
    }

    return 0;
}
