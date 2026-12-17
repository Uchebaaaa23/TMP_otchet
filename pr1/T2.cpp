
#include <iostream>
#include <string>

// 2.1. Проверка цифры
bool isDigit(char symbol) {
    return symbol >= '0' && symbol <= '9';
}

// 2.2. Большее из двух чисел
int maximum(int first, int second) {
    if (first >= second) {
        return first;
    }

    return second;
}

// 2.3. Передача по значению
void changeValue(int value) {
    value = 100;
    std::cout << "Inside function: " << value << '\n';
}

// 2.4. Передача по ссылке
void changeValueByReference(int& value) {
    value = 100;
}

// 2.5. Константная ссылка
void printText(const std::string& text) {
    std::cout << text << '\n';
}

// 2.7. Контракт функции
// Checks whether text is nonempty and contains only '0'..'9'.
// Does not modify text.
// Returns false for an empty string.

// 2.6. Строка из цифр и ранний выход
bool containsOnlyDigits(const std::string& text) {
    if (text.empty()) {
        return false;
    }

    for (char symbol : text) {
        if (!isDigit(symbol)) {
            return false;
        }
    }

    return true;
}

int main() {
    std::cout << std::boolalpha;

    std::cout << isDigit('0') << ' '
              << isDigit('9') << ' '
              << isDigit('a') << ' '
              << isDigit('-') << ' '
              << isDigit(' ') << '\n';

    std::cout << maximum(3, 7) << '\n';
    std::cout << maximum(7, 3) << '\n';
    std::cout << maximum(5, 5) << '\n';

    int number = 7;

    changeValue(number);

    std::cout << "After call: " << number << '\n';

    int number2 = 7;
    changeValueByReference(number2);

    std::cout << "After reference call: " << number2 << '\n';

    printText("Some text");

    std::cout << containsOnlyDigits("12345") << '\n';
    std::cout << containsOnlyDigits("12a45") << '\n';
    std::cout << containsOnlyDigits("") << '\n';

    return 0;
}
