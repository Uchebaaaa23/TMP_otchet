
#include <iostream>
#include <vector>
#include <string>

long long sumValues(const std::vector<int>& values) {
    long long sum = 0;

    for (int value : values) {
        sum += value;
    }

    return sum;
}

std::size_t countNegative(const std::vector<int>& values) {
    std::size_t count = 0;

    for (int value : values) {
        if (value < 0) {
            ++count;
        }
    }

    return count;
}

std::vector<int> selectPositive(
    const std::vector<int>& values
) {
    std::vector<int> result;

    for (int value : values) {
        if (value > 0) {
            result.push_back(value);
        }
    }

    return result;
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

int main() {
    int count = 0;

    if (!(std::cin >> count) || count < 0) {
        std::cerr << "Invalid element count\n";
        return 1;
    }

    std::vector<int> values;

    for (int i = 0; i < count; ++i) {
        int value = 0;

        if (!(std::cin >> value)) {
            std::cerr << "Invalid element\n";
            return 1;
        }

        values.push_back(value);
    }

    std::cout << "Size: " << values.size() << '\n';

    std::cout << "Index traversal:\n";
    for (std::size_t i = 0; i < values.size(); ++i) {
        std::cout << i << ": " << values[i] << '\n';
    }

    std::cout << "Range traversal:\n";
    for (int value : values) {
        std::cout << value << '\n';
    }

    std::cout << "Sum: " << sumValues(values) << '\n';
    std::cout << "Negative: " << countNegative(values) << '\n';

    std::vector<int> positive = selectPositive(values);

    std::cout << "Positive: ";
    for (int value : positive) {
        std::cout << value << ' ';
    }
    std::cout << '\n';

    std::cout << "Before changing copy: ";
    for (int value : values) {
        std::cout << value << ' ';
    }
    std::cout << '\n';

    for (int value : values) {
        value = 0;
    }

    std::cout << "After changing copy: ";
    for (int value : values) {
        std::cout << value << ' ';
    }
    std::cout << '\n';

    for (int& value : values) {
        value = 0;
    }

    std::cout << "After changing by reference: ";
    for (int value : values) {
        std::cout << value << ' ';
    }
    std::cout << '\n';

    std::vector<std::string> tokens = splitTokens("1||2|");

    std::cout << "Tokens:\n";
    for (const std::string& token : tokens) {
        std::cout << "[" << token << "]\n";
    }

    std::vector<std::string> emptyTokens = splitTokens("");

    std::cout << "Empty string tokens: "
              << emptyTokens.size() << '\n';

    return 0;
}
