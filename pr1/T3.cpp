
#include <iostream>
#include <string>

// 3.1. Размер строки и обход символов
void printCharacters(const std::string& text) {
    std::cout << "Length: " << text.size() << '\n';

    if (text.empty()) {
        std::cout << "The string is empty\n";
        return;
    }

    for (std::size_t i = 0; i < text.size(); ++i) {
        std::cout << i << ": " << text[i] << '\n';
    }
}

// 3.5. Поиск всех разделителей
void printAllSeparators(const std::string& text) {
    std::size_t position = text.find('|');

    while (position != std::string::npos) {
        std::cout << position << '\n';
        position = text.find('|', position + 1);
    }
}

// 3.6. Разбиение с сохранением пустых элементов
void printTokens(const std::string& data) {
    if (data.empty()) {
        std::cout << "Empty sequence\n";
        return;
    }

    std::size_t start = 0;
    std::size_t number = 1;

    while (true) {
        std::size_t separator = data.find('|', start);

        std::string token = data.substr(
            start,
            separator == std::string::npos
                ? std::string::npos
                : separator - start
        );

        std::cout << number << ": [" << token << "]\n";

        if (separator == std::string::npos) {
            break;
        }

        start = separator + 1;
        ++number;
    }
}

int main() {
    // 3.1. Размер строки и обход символов
    printCharacters("12|-7|+5");
    printCharacters("");

    // 3.2. Поиск разделителя
    std::string examples[] = {
        "12|34",
        "1234",
        "|1234",
        "1234|"
    };

    for (const std::string& text : examples) {
        std::size_t separator = text.find('|');

        if (separator == std::string::npos) {
            std::cout << "Separator not found\n";
        } else {
            std::cout << "Separator index: "
                      << separator << '\n';
        }
    }

    // 3.3. Выделение трёх элементов
    std::string text3 = "12|-7|+5";

    std::size_t firstSeparator = text3.find('|');
    std::size_t secondSeparator =
        text3.find('|', firstSeparator + 1);

    std::string first =
        text3.substr(0, firstSeparator);

    std::string second =
        text3.substr(
            firstSeparator + 1,
            secondSeparator - firstSeparator - 1
        );

    std::string third =
        text3.substr(secondSeparator + 1);

    std::cout << "first: [" << first << "]\n";
    std::cout << "second: [" << second << "]\n";
    std::cout << "third: [" << third << "]\n";

    // 3.4. Тернарный оператор и длина подстроки
    std::string text = "12|34";
    std::size_t start = 0;
    std::size_t separator = text.find('|');

    std::size_t length =
        separator == std::string::npos
            ? std::string::npos
            : separator - start;

    std::cout << "length: " << length << '\n';

    // 3.5. Поиск всех разделителей
    std::cout << "All separator positions:\n";
    printAllSeparators("12|-7|+5|");

    // 3.6. Разбиение с сохранением пустых элементов
    std::cout << "Tokens:\n";
    printTokens("10||20|");

    // 3.7. Диагностическое сообщение
    std::size_t position = 3;
    std::string reason = "пустой элемент";

    std::string message =
        std::string("Ошибка в элементе №") +
        std::to_string(position) +
        ": " +
        reason +
        ".";

    std::cout << message << '\n';

    // 3.8. Пустой файл и пустой элемент
    std::cout << "Empty file:\n";
    printTokens("");

    std::cout << "Sequence with empty elements:\n";
    printTokens("|");

    return 0;
}
