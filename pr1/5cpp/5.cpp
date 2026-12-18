#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>

bool isDigit(char symbol) {
    return symbol >= '0' && symbol <= '9';
}

void requireNonNegative(int value) {
    if (value < 0)
        throw std::runtime_error("Negative value is not allowed");
}

void validateNumberToken(const std::string& token, std::size_t position) {
    const std::string prefix = std::string("Ошибка в элементе №")
        + std::to_string(position) + ": ";
    if (token.empty())
        throw std::runtime_error(prefix + "пустой элемент.");
    std::size_t start = 0;
    if (token[0] == '+' || token[0] == '-') start = 1;
    if (start == token.size())
        throw std::runtime_error(prefix + "после знака нет цифр.");
    for (std::size_t i = start; i < token.size(); ++i) {
        if (!isDigit(token[i]))
            throw std::runtime_error(prefix + "недопустимый символ в позиции "
                                     + std::to_string(i + 1) + ".");
    }
}

int parseNumber(const std::string& token, std::size_t position) {
    validateNumberToken(token, position);
    const std::string prefix = std::string("Ошибка в элементе №")
        + std::to_string(position) + ": ";
    std::size_t processed = 0;
    int value = 0;
    try {
        value = std::stoi(token, &processed, 10);
    } catch (const std::invalid_argument&) {
        throw std::runtime_error(prefix + "невозможно преобразовать в число.");
    } catch (const std::out_of_range&) {
        throw std::runtime_error(prefix + "число выходит за диапазон int.");
    }
    if (processed != token.size())
        throw std::runtime_error(prefix + "число преобразовано не полностью.");
    return value;
}

int main() {
    try {
        try {
            requireNonNegative(-3);
        } catch (const std::runtime_error& error) {
            std::cerr << error.what() << '\n';
        }

        std::size_t processed = 0;
        int parsed = std::stoi("12abc", &processed, 10);
        std::cout << parsed << " processed=" << processed << '\n';

        std::cout << parseNumber("123", 1) << '\n';
        std::cout << parseNumber("-42", 2) << '\n';
        std::cout << parseNumber("+17", 3) << '\n';
        std::cout << parseNumber("0012", 4) << '\n';

        std::cout << "int min: " << std::numeric_limits<int>::min() << '\n';
        std::cout << "int max: " << std::numeric_limits<int>::max() << '\n';
        const std::string tooLarge =
            std::to_string(std::numeric_limits<int>::max()) + "0";
        const std::string tooSmall =
            std::to_string(std::numeric_limits<int>::min()) + "0";
        try { (void)parseNumber(tooLarge, 5); }
        catch (const std::exception& error) { std::cerr << error.what() << '\n'; }
        try { (void)parseNumber(tooSmall, 6); }
        catch (const std::exception& error) { std::cerr << error.what() << '\n'; }
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
    return 0;
}
