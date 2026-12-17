#include <fstream>
#include <iostream>
#include <iterator>
#include <stdexcept>
#include <string>
#include <vector>

bool isDigit(char symbol) {
    return symbol >= '0' && symbol <= '9';
}

void validateNumberToken(const std::string& token, std::size_t position) {
    const std::string prefix = "Ошибка в элементе №" + std::to_string(position) + ": ";
    if (token.empty()) throw std::runtime_error(prefix + "пустой элемент.");
    std::size_t start = (token[0] == '+' || token[0] == '-') ? 1 : 0;
    if (start == token.size())
        throw std::runtime_error(prefix + "после знака нет цифр.");
    for (std::size_t i = start; i < token.size(); ++i)
        if (!isDigit(token[i]))
            throw std::runtime_error(prefix + "недопустимый символ в позиции "
                                     + std::to_string(i + 1) + ".");
}

int parseNumber(const std::string& token, std::size_t position) {
    validateNumberToken(token, position);
    std::size_t processed = 0;
    int value = 0;
    try {
        value = std::stoi(token, &processed, 10);
    } catch (const std::invalid_argument&) {
        throw std::runtime_error("Невозможно преобразовать элемент №"
                                 + std::to_string(position) + " в число.");
    } catch (const std::out_of_range&) {
        throw std::runtime_error("Число в элементе №"
                                 + std::to_string(position) + " выходит за диапазон int.");
    }
    if (processed != token.size())
        throw std::runtime_error("Число в элементе №"
                                 + std::to_string(position) + " преобразовано не полностью.");
    return value;
}

std::string readTextFile(const std::string& filename) {
    std::ifstream file(filename, std::ios::binary);
    if (!file.is_open())
        throw std::runtime_error("Не удалось открыть входной файл: " + filename);
    std::string data;
    char symbol = '\0';
    while (file.get(symbol)) data.push_back(symbol);
    if (file.bad() || !file.eof())
        throw std::runtime_error("Ошибка чтения файла: " + filename);
    return data;
}

std::string readTextFileWithIterators(std::ifstream& file) {
    return std::string{
        std::istreambuf_iterator<char>(file),
        std::istreambuf_iterator<char>()
    };
}

std::vector<std::string> splitTokens(const std::string& data) {
    std::vector<std::string> tokens;
    if (data.empty()) return tokens;
    std::size_t start = 0;
    while (true) {
        const std::size_t separator = data.find('|', start);
        tokens.push_back(data.substr(
            start, separator == std::string::npos
                ? std::string::npos : separator - start
        ));
        if (separator == std::string::npos) break;
        start = separator + 1;
    }
    return tokens;
}

std::vector<int> readNumbers(const std::string& filename) {
    const std::string data = readTextFile(filename);
    const std::vector<std::string> tokens = splitTokens(data);
    std::vector<int> values;
    for (std::size_t i = 0; i < tokens.size(); ++i)
        values.push_back(parseNumber(tokens[i], i + 1));
    return values;
}

void writeResults(const std::string& filename, long long leftSum,
                  long long rightSum) {
    std::ofstream file(filename, std::ios::out | std::ios::trunc);
    if (!file.is_open())
        throw std::runtime_error("Не удалось открыть выходной файл: " + filename);
    file << "left_sum=" << leftSum << '\n';
    file << "right_sum=" << rightSum;
    file.close();
    if (!file)
        throw std::runtime_error("Ошибка записи или закрытия файла: " + filename);
}

int main(int argc, char* argv[]) {
    if (argc != 3) {
        std::cerr << "Usage: program input.txt output.txt\n";
        return 1;
    }
    try {
        const std::vector<int> values = readNumbers(argv[1]);
        long long sum = 0;
        for (int value : values) sum += value;
        writeResults(argv[2], sum, 0);
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
    return 0;
}
