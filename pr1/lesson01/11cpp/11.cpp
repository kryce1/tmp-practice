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
    explicit Node(int number) : value(number), left(nullptr), right(nullptr) {}
};

void check(bool condition, const std::string& message) {
    if (!condition)
        throw std::logic_error("Test failed: " + message);
}

long long checkedAdd(long long a, long long b) {
    constexpr long long minimum = std::numeric_limits<long long>::min();
    constexpr long long maximum = std::numeric_limits<long long>::max();
    if (b > 0 && a > maximum - b)
        throw std::overflow_error("Sum is too large");
    if (b < 0 && a < minimum - b)
        throw std::overflow_error("Sum is too small");
    return a + b;
}

bool isDigit(char symbol) {
    return symbol >= '0' && symbol <= '9';
}

int parseNumber(const std::string& token, std::size_t position) {
    const std::string prefix = "Ошибка в элементе №"
        + std::to_string(position) + ": ";
    if (token.empty()) throw std::runtime_error(prefix + "пустой элемент.");
    std::size_t start = (token[0] == '+' || token[0] == '-') ? 1 : 0;
    if (start == token.size())
        throw std::runtime_error(prefix + "после знака нет цифр.");
    for (std::size_t i = start; i < token.size(); ++i)
        if (!isDigit(token[i]))
            throw std::runtime_error(prefix + "недопустимый символ в позиции "
                                     + std::to_string(i + 1) + ".");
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

std::vector<int> parseSequence(const std::string& data) {
    std::vector<int> values;
    if (data.empty()) return values;
    std::size_t start = 0, position = 1;
    while (true) {
        const std::size_t separator = data.find('|', start);
        const std::string token = data.substr(
            start, separator == std::string::npos
                ? std::string::npos : separator - start
        );
        values.push_back(parseNumber(token, position));
        if (separator == std::string::npos) break;
        start = separator + 1;
        ++position;
    }
    return values;
}

void insertNode(Node*& root, int value) {
    if (root == nullptr) {
        root = new Node(value);
        return;
    }
    if (value < root->value) insertNode(root->left, value);
    else insertNode(root->right, value);
}

void insertNodeIterative(Node*& root, int value) {
    Node** link = &root;
    while (*link != nullptr) {
        Node* current = *link;
        if (value < current->value) link = &current->left;
        else link = &current->right;
    }
    *link = new Node(value);
}

bool sameTree(const Node* first, const Node* second) {
    if (first == nullptr || second == nullptr) return first == second;
    return first->value == second->value
        && sameTree(first->left, second->left)
        && sameTree(first->right, second->right);
}

long long sumSubtree(const Node* root) {
    if (root == nullptr) return 0;
    const long long leftSum = sumSubtree(root->left);
    const long long rightSum = sumSubtree(root->right);
    return checkedAdd(
        checkedAdd(static_cast<long long>(root->value), leftSum),
        rightSum
    );
}

long long sumSubtreeIterative(const Node* root) {
    std::vector<const Node*> pending;
    if (root != nullptr) pending.push_back(root);
    long long sum = 0;
    while (!pending.empty()) {
        const Node* current = pending.back();
        pending.pop_back();
        sum = checkedAdd(sum, current->value);
        if (current->right != nullptr) pending.push_back(current->right);
        if (current->left != nullptr) pending.push_back(current->left);
    }
    return sum;
}

bool isValidBst(const Node* root,
                std::optional<int> lower = std::nullopt,
                std::optional<int> upper = std::nullopt) {
    if (root == nullptr) return true;
    if (lower.has_value() && root->value < *lower) return false;
    if (upper.has_value() && root->value >= *upper) return false;
    return isValidBst(root->left, lower, std::optional<int>{root->value})
        && isValidBst(root->right, std::optional<int>{root->value}, upper);
}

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

Node* buildTreeFromFile(const std::string& filename) {
    std::ifstream file(filename, std::ios::binary);
    if (!file.is_open())
        throw std::runtime_error("Ошибка открытия входного файла: " + filename);

    Node* root = nullptr;
    std::string token;
    std::size_t position = 1;
    bool sawAnyCharacter = false;
    char symbol = '\0';
    try {
        while (file.get(symbol)) {
            sawAnyCharacter = true;
            if (symbol == '|') {
                insertNodeIterative(root, parseNumber(token, position));
                token.clear();
                ++position;
            } else {
                token.push_back(symbol);
            }
        }
        if (file.bad() || !file.eof())
            throw std::runtime_error("Ошибка чтения файла: " + filename);
        if (sawAnyCharacter)
            insertNodeIterative(root, parseNumber(token, position));
        return root;
    } catch (...) {
        destroyTreeIterative(root);
        throw;
    }
}

void expectParseError(const std::string& token, std::size_t position) {
    try {
        (void)parseNumber(token, position);
    } catch (const std::runtime_error& error) {
        const std::string marker = "№" + std::to_string(position) + ":";
        check(std::string(error.what()).find(marker) != std::string::npos,
              "Wrong element number");
        return;
    }
    throw std::logic_error("Expected parseNumber to throw");
}

void testParsing() {
    check(parseNumber("0", 1) == 0, "Zero");
    check(parseNumber("-42", 2) == -42, "Negative");
    check(parseNumber("+17", 3) == 17, "Explicit plus");
    check(parseNumber("0012", 4) == 12, "Leading zeros");
    check(parseNumber(std::to_string(std::numeric_limits<int>::min()), 1)
          == std::numeric_limits<int>::min(), "Minimum int");
    check(parseNumber(std::to_string(std::numeric_limits<int>::max()), 1)
          == std::numeric_limits<int>::max(), "Maximum int");

    expectParseError("", 1);
    expectParseError("+", 2);
    expectParseError("-", 3);
    expectParseError("12abc", 4);
    expectParseError(" 12", 5);
    expectParseError("12 ", 6);
    expectParseError("1.5", 7);
    expectParseError("2\n", 8);

    expectParseError(std::to_string(std::numeric_limits<int>::max()) + "0", 9);
    expectParseError(std::to_string(std::numeric_limits<int>::min()) + "0", 10);

    check(parseSequence("").empty(), "Empty sequence");
    const std::vector<int> expected{12, -7, 5};
    check(parseSequence("12|-7|+5") == expected, "Sequence parsing");
}

int main() {
    try {
        testParsing();

        const std::vector<int> values{8, 3, 10, 1, 6, 14, 4, 7, 13};
        Node* recursiveTree = nullptr;
        Node* iterativeTree = nullptr;
        try {
            for (int value : values) {
                insertNode(recursiveTree, value);
                insertNodeIterative(iterativeTree, value);
            }
            check(sameTree(recursiveTree, iterativeTree), "Iterative insertion");
            check(isValidBst(recursiveTree), "BST invariant");
            check(sumSubtree(recursiveTree) == sumSubtreeIterative(recursiveTree),
                  "Iterative subtree sum");
            check(sumSubtree(recursiveTree) == 66, "Total tree sum");
        } catch (...) {
            destroyTreeIterative(recursiveTree);
            destroyTreeIterative(iterativeTree);
            throw;
        }
        destroyTreeIterative(recursiveTree);
        destroyTreeIterative(iterativeTree);

        bool overflowDetected = false;
        try {
            (void)checkedAdd(std::numeric_limits<long long>::max(), 1);
        } catch (const std::overflow_error&) {
            overflowDetected = true;
        }
        check(overflowDetected, "Checked addition overflow");

        std::cout << "All tests passed\n";
        return 0;
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
