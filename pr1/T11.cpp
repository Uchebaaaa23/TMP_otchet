
#include <cstddef>
#include <fstream>
#include <iostream>
#include <limits>
#include <optional>
#include <stdexcept>
#include <string>
#include <vector>

struct Node {
    int value;
    Node* left;
    Node* right;

    explicit Node(int number)
        : value(number), left(nullptr), right(nullptr) {}
};

// Проверка условия
void check(bool condition, const std::string& message) {
    if (!condition) {
        throw std::logic_error("Test failed: " + message);
    }
}

// Проверка цифры
bool isDigit(char symbol) {
    return symbol >= '0' && symbol <= '9';
}

// Формирование ошибки
std::runtime_error tokenError(
    std::size_t position,
    const std::string& reason
) {
    return std::runtime_error(
        std::string("Ошибка в элементе №")
        + std::to_string(position)
        + ": " + reason + "."
    );
}

// Преобразование строки в целое число
int parseNumber(const std::string& token, std::size_t position) {
    if (token.empty()) {
        throw tokenError(position, "пустой элемент");
    }

    std::size_t start = 0;

    if (token[0] == '+' || token[0] == '-') {
        start = 1;
    }

    if (start == token.size()) {
        throw tokenError(position, "после знака нет цифр");
    }

    for (std::size_t i = start; i < token.size(); ++i) {
        if (!isDigit(token[i])) {
            throw tokenError(
                position,
                "недопустимый символ в позиции "
                + std::to_string(i + 1)
            );
        }
    }

    std::size_t processed = 0;
    int value = 0;

    try {
        value = std::stoi(token, &processed, 10);
    } catch (const std::invalid_argument&) {
        throw tokenError(
            position,
            "невозможно преобразовать в число"
        );
    } catch (const std::out_of_range&) {
        throw tokenError(
            position,
            "число выходит за диапазон int"
        );
    }

    if (processed != token.size()) {
        throw tokenError(
            position,
            "число преобразовано не полностью"
        );
    }

    return value;
}

// Проверка ожидаемой ошибки
void expectParseError(
    const std::string& token,
    std::size_t position
) {
    try {
        static_cast<void>(parseNumber(token, position));
    } catch (const std::runtime_error& error) {
        const std::string marker =
            std::string("№") + std::to_string(position) + ":";

        check(
            std::string(error.what()).find(marker)
                != std::string::npos,
            "Wrong element number"
        );

        return;
    }

    throw std::logic_error("Expected parseNumber to throw");
}

// Разбор последовательности
std::vector<int> parseSequence(const std::string& data) {
    std::vector<int> values;

    if (data.empty()) {
        return values;
    }

    std::size_t start = 0;
    std::size_t position = 1;

    while (true) {
        const std::size_t separator = data.find('|', start);

        const std::size_t length =
            separator == std::string::npos
                ? std::string::npos
                : separator - start;

        const std::string token = data.substr(start, length);

        values.push_back(parseNumber(token, position));

        if (separator == std::string::npos) {
            break;
        }

        start = separator + 1;
        ++position;
    }

    return values;
}

// Автоматические проверки разбора
void testParsing() {
    check(parseNumber("0", 1) == 0, "Zero");
    check(parseNumber("-42", 2) == -42, "Negative");
    check(parseNumber("+17", 3) == 17, "Explicit plus");
    check(parseNumber("0012", 4) == 12, "Leading zeros");

    check(
        parseNumber(
            std::to_string(std::numeric_limits<int>::min()), 1
        ) == std::numeric_limits<int>::min(),
        "Minimum int"
    );

    check(
        parseNumber(
            std::to_string(std::numeric_limits<int>::max()), 1
        ) == std::numeric_limits<int>::max(),
        "Maximum int"
    );

    expectParseError("", 1);
    expectParseError("+", 2);
    expectParseError("-", 3);
    expectParseError("12abc", 4);
    expectParseError(" 12", 5);
    expectParseError("12 ", 6);
    expectParseError("1.5", 7);
    expectParseError("2\n", 8);

    const std::string tooLarge =
        std::to_string(std::numeric_limits<int>::max()) + "0";

    const std::string tooSmall =
        std::to_string(std::numeric_limits<int>::min()) + "0";

    expectParseError(tooLarge, 9);
    expectParseError(tooSmall, 10);

    check(parseSequence("").empty(), "Empty sequence");

    const std::vector<int> expected{12, -7, 5};

    check(
        parseSequence("12|-7|+5") == expected,
        "Sequence parsing"
    );
}

// Рекурсивная вставка для сравнения
void insertNode(Node*& root, int value) {
    if (root == nullptr) {
        root = new Node(value);
        return;
    }

    if (value < root->value) {
        insertNode(root->left, value);
    } else {
        insertNode(root->right, value);
    }
}

// Итеративная вставка
void insertNodeIterative(Node*& root, int value) {
    Node** link = &root;

    while (*link != nullptr) {
        Node* current = *link;

        if (value < current->value) {
            link = &current->left;
        } else {
            link = &current->right;
        }
    }

    *link = new Node(value);
}

// Сравнение деревьев
bool sameTree(const Node* first, const Node* second) {
    if (first == nullptr || second == nullptr) {
        return first == second;
    }

    return first->value == second->value
        && sameTree(first->left, second->left)
        && sameTree(first->right, second->right);
}

// Проверяемое сложение
long long checkedAdd(long long a, long long b) {
    constexpr long long minimum =
        std::numeric_limits<long long>::min();

    constexpr long long maximum =
        std::numeric_limits<long long>::max();

    if (b > 0 && a > maximum - b) {
        throw std::overflow_error("Sum is too large");
    }

    if (b < 0 && a < minimum - b) {
        throw std::overflow_error("Sum is too small");
    }

    return a + b;
}

// Рекурсивная сумма
long long sumSubtree(const Node* root) {
    if (root == nullptr) {
        return 0;
    }

    return checkedAdd(
        checkedAdd(
            static_cast<long long>(root->value),
            sumSubtree(root->left)
        ),
        sumSubtree(root->right)
    );
}

// Итеративное вычисление суммы
long long sumSubtreeIterative(const Node* root) {
    std::vector<const Node*> pending;

    if (root != nullptr) {
        pending.push_back(root);
    }

    long long sum = 0;

    while (!pending.empty()) {
        const Node* current = pending.back();
        pending.pop_back();

        sum = checkedAdd(sum, current->value);

        if (current->right != nullptr) {
            pending.push_back(current->right);
        }

        if (current->left != nullptr) {
            pending.push_back(current->left);
        }
    }

    return sum;
}

// Проверка инварианта бинарного дерева поиска
bool isValidBst(
    const Node* root,
    std::optional<int> lower = std::nullopt,
    std::optional<int> upper = std::nullopt
) {
    if (root == nullptr) {
        return true;
    }

    if (lower.has_value() && root->value < *lower) {
        return false;
    }

    if (upper.has_value() && root->value >= *upper) {
        return false;
    }

    return isValidBst(
        root->left,
        lower,
        std::optional<int>{root->value}
    ) && isValidBst(
        root->right,
        std::optional<int>{root->value},
        upper
    );
}

// Удаление дерева без рекурсии
void destroyTreeIterative(Node*& root) noexcept {
    while (root != nullptr) {
        if (root->left != nullptr) {
            Node* left = root->left;

            root->left = left->right;
            left->right = root;
            root = left;
        } else {
            Node* right = root->right;

            delete root;
            root = right;
        }
    }
}

// Потоковое построение дерева из файла
Node* buildTreeFromFile(const std::string& filename) {
    std::ifstream file(filename, std::ios::binary);

    if (!file.is_open()) {
        throw std::runtime_error(
            "Ошибка открытия входного файла: " + filename
        );
    }

    Node* root = nullptr;
    std::string token;
    std::size_t position = 1;
    bool sawAnyCharacter = false;
    char symbol = '\0';

    try {
        while (file.get(symbol)) {
            sawAnyCharacter = true;

            if (symbol == '|') {
                const int value = parseNumber(token, position);
                insertNodeIterative(root, value);

                token.clear();
                ++position;
            } else {
                token.push_back(symbol);
            }
        }

        if (file.bad() || !file.eof()) {
            throw std::runtime_error(
                "Ошибка чтения файла: " + filename
            );
        }

        if (sawAnyCharacter) {
            const int value = parseNumber(token, position);
            insertNodeIterative(root, value);
        }

        return root;
    } catch (...) {
        destroyTreeIterative(root);
        throw;
    }
}

// Запись результатов в файл
void writeResults(
    const std::string& filename,
    long long leftSum,
    long long rightSum
) {
    std::ofstream file(
        filename,
        std::ios::binary | std::ios::trunc
    );

    if (!file.is_open()) {
        throw std::runtime_error(
            "Ошибка открытия выходного файла: " + filename
        );
    }

    file << "left_sum=" << leftSum
         << '\n'
         << "right_sum=" << rightSum;

    if (!file) {
        throw std::runtime_error(
            "Ошибка записи в файл: " + filename
        );
    }

    file.close();

    if (!file) {
        throw std::runtime_error(
            "Ошибка закрытия выходного файла: " + filename
        );
    }
}

// Проверки работы с деревом
void testTreeFunctions() {
    const std::vector<int> values{
        8, 3, 10, 1, 6, 14, 4, 7, 13
    };

    Node* recursiveRoot = nullptr;
    Node* iterativeRoot = nullptr;

    try {
        for (int value : values) {
            insertNode(recursiveRoot, value);
            insertNodeIterative(iterativeRoot, value);
        }

        check(
            sameTree(recursiveRoot, iterativeRoot),
            "Iterative insertion"
        );

        check(
            isValidBst(iterativeRoot),
            "BST invariant"
        );

        check(
            sumSubtreeIterative(iterativeRoot->left)
                == sumSubtree(iterativeRoot->left),
            "Left subtree sum"
        );

        check(
            sumSubtreeIterative(iterativeRoot->right)
                == sumSubtree(iterativeRoot->right),
            "Right subtree sum"
        );

        check(
            sumSubtreeIterative(iterativeRoot->left) == 21,
            "Expected left sum"
        );

        check(
            sumSubtreeIterative(iterativeRoot->right) == 37,
            "Expected right sum"
        );
    } catch (...) {
        destroyTreeIterative(recursiveRoot);
        destroyTreeIterative(iterativeRoot);
        throw;
    }

    destroyTreeIterative(recursiveRoot);
    destroyTreeIterative(iterativeRoot);

    check(
        recursiveRoot == nullptr && iterativeRoot == nullptr,
        "Tree destruction"
    );
}

// Основная функция
int main(int argc, char* argv[]) {
    Node* root = nullptr;

    try {
        testParsing();
        testTreeFunctions();

        std::cout << "All tests passed\n";

        if (argc != 3) {
            std::cerr
                << "Usage: program input.txt output.txt\n";
            return 1;
        }

        root = buildTreeFromFile(argv[1]);

        long long leftSum = 0;
        long long rightSum = 0;

        if (root != nullptr) {
            leftSum = sumSubtreeIterative(root->left);
            rightSum = sumSubtreeIterative(root->right);
        }

        writeResults(argv[2], leftSum, rightSum);

        destroyTreeIterative(root);

        return 0;
    } catch (const std::exception& error) {
        destroyTreeIterative(root);

        std::cerr << error.what() << '\n';
        return 1;
    } catch (...) {
        destroyTreeIterative(root);

        std::cerr << "Unknown error\n";
        return 1;
    }
}
