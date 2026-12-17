
#include <iostream>
#include <string>
#include <vector>
#include <stdexcept>
#include <limits>

bool isDigit(char symbol) {
    return symbol >= '0' && symbol <= '9';
}

void requireNonNegative(int value) {
    if (value < 0) {
        throw std::runtime_error(
            "Negative value is not allowed"
        );
    }
}

void validateNumberToken(
    const std::string& token,
    std::size_t position
) {
    std::string prefix =
        std::string("Ошибка в элементе №") +
        std::to_string(position) + ": ";

    if (token.empty()) {
        throw std::runtime_error(
            prefix + "пустой элемент."
        );
    }

    std::size_t start = 0;

    if (token[0] == '+' || token[0] == '-') {
        start = 1;
    }

    if (start == token.size()) {
        throw std::runtime_error(
            prefix + "после знака нет цифр."
        );
    }

    for (std::size_t i = start; i < token.size(); ++i) {
        if (!isDigit(token[i])) {
            throw std::runtime_error(
                prefix +
                "недопустимый символ в позиции " +
                std::to_string(i + 1) + "."
            );
        }
    }
}

int parseNumber(
    const std::string& token,
    std::size_t position
) {
    validateNumberToken(token, position);

    std::string prefix =
        std::string("Ошибка в элементе №") +
        std::to_string(position) + ": ";

    std::size_t processed = 0;
    int value = 0;

    try {
        value = std::stoi(token, &processed, 10);
    }
    catch (const std::invalid_argument&) {
        throw std::runtime_error(
            prefix + "невозможно преобразовать в число."
        );
    }
    catch (const std::out_of_range&) {
        throw std::runtime_error(
            prefix + "число выходит за диапазон int."
        );
    }

    if (processed != token.size()) {
        throw std::runtime_error(
            prefix + "число преобразовано не полностью."
        );
    }

    return value;
}

int main() {
    try {
        std::cout << "Exception check:\n";

        try {
            requireNonNegative(-3);
        }
        catch (const std::runtime_error& error) {
            std::cout << error.what() << '\n';
        }

        std::cout << "\nString conversion:\n";

        std::vector<std::string> examples = {
            "123", "-42", "+17", "0012", "12abc", "abc"
        };

        for (const std::string& token : examples) {
            try {
                std::size_t processed = 0;
                int value = std::stoi(token, &processed, 10);

                std::cout << token << " -> "
                          << value << ", processed: "
                          << processed << '\n';
            }
            catch (const std::invalid_argument&) {
                std::cout << token
                          << " -> invalid_argument\n";
            }
        }

        std::cout << "\nNumber parsing:\n";

        std::vector<std::string> tokens = {
            "12", "-7", "+5", "", "+", "12abc",
            "2147483648", "-2147483649"
        };

        for (std::size_t i = 0; i < tokens.size(); ++i) {
            try {
                int value = parseNumber(tokens[i], i + 1);
                std::cout << i + 1 << ": "
                          << tokens[i] << " -> "
                          << value << '\n';
            }
            catch (const std::exception& error) {
                std::cout << error.what() << '\n';
            }
        }

        std::cout << "\nInteger limits:\n";

        std::string minimumText =
            std::to_string(std::numeric_limits<int>::min());

        std::string maximumText =
            std::to_string(std::numeric_limits<int>::max());

        std::string tooLarge = maximumText + "0";
        std::string tooSmall = minimumText + "0";

        std::cout << "Minimum: " << minimumText << '\n';
        std::cout << "Maximum: " << maximumText << '\n';
        std::cout << "Too large: " << tooLarge << '\n';
        std::cout << "Too small: " << tooSmall << '\n';
    }
    catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }

    return 0;
}
