
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <stdexcept>

bool isDigit(char symbol) {
    return symbol >= '0' && symbol <= '9';
}

std::vector<std::string> splitTokens(
    const std::string& data
) {
    std::vector<std::string> tokens;

    if (data.empty()) {
        return tokens;
    }

    std::size_t start = 0;

    while (true) {
        std::size_t separator = data.find('|', start);

        tokens.push_back(
            data.substr(
                start,
                separator == std::string::npos
                    ? std::string::npos
                    : separator - start
            )
        );

        if (separator == std::string::npos) {
            break;
        }

        start = separator + 1;
    }

    return tokens;
}

void validateNumberToken(
    const std::string& token,
    std::size_t position
) {
    std::string prefix =
        "Ошибка в элементе №" +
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
        "Ошибка в элементе №" +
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

std::string readTextFile(const std::string& filename) {
    std::ifstream file(filename, std::ios::binary);

    if (!file.is_open()) {
        throw std::runtime_error(
            "Не удалось открыть входной файл: " + filename
        );
    }

    std::string data;
    char symbol = '\0';

    while (file.get(symbol)) {
        data.push_back(symbol);
    }

    if (file.bad() || !file.eof()) {
        throw std::runtime_error(
            "Ошибка чтения файла: " + filename
        );
    }

    return data;
}

std::vector<int> readNumbers(
    const std::string& filename
) {
    std::string data = readTextFile(filename);
    std::vector<std::string> tokens = splitTokens(data);

    std::vector<int> values;

    for (std::size_t i = 0; i < tokens.size(); ++i) {
        values.push_back(parseNumber(tokens[i], i + 1));
    }

    return values;
}

void writeResults(
    const std::string& filename,
    long long leftSum,
    long long rightSum
) {
    std::ofstream file(
        filename,
        std::ios::out | std::ios::trunc
    );

    if (!file.is_open()) {
        throw std::runtime_error(
            "Не удалось открыть выходной файл: " + filename
        );
    }

    file << "left_sum=" << leftSum << '\n';
    file << "right_sum=" << rightSum << '\n';

    file.close();

    if (!file) {
        throw std::runtime_error(
            "Ошибка записи или закрытия файла: " + filename
        );
    }
}

int main() {
    try {
        const std::string inputFilename = "input.txt";
        const std::string outputFilename = "result.txt";

        std::vector<int> values = readNumbers(inputFilename);

        long long leftSum = 0;
        long long rightSum = 0;

        for (std::size_t i = 0; i < values.size(); ++i) {
            if (i < values.size() / 2) {
                leftSum += values[i];
            } else {
                rightSum += values[i];
            }
        }

        writeResults(outputFilename, leftSum, rightSum);

        std::cout << "Numbers read: " << values.size() << '\n';
        std::cout << "Numbers: ";

        for (int value : values) {
            std::cout << value << ' ';
        }

        std::cout << '\n';
        std::cout << "Left sum: " << leftSum << '\n';
        std::cout << "Right sum: " << rightSum << '\n';
        std::cout << "Results written to "
                  << outputFilename << '\n';
    }
    catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }

    return 0;
}
