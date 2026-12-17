#include <iostream>
#include <limits>

bool isDigit(char symbol) {
    return symbol >= '0' && symbol <= '9';
}

void printSign(int value) {
    if (value < 0) std::cout << "Negative\n";
    else if (value == 0) std::cout << "Zero\n";
    else std::cout << "Positive\n";
}

void describeCharacter(char symbol) {
    if (isDigit(symbol)) std::cout << "Digit\n";
    else if (symbol == '+') std::cout << "Plus sign\n";
    else if (symbol == '-') std::cout << "Minus sign\n";
    else std::cout << "Other character\n";
}

void readAndCompareTwoNumbers() {
    int a = 0, b = 0;
    std::cout << "Enter two integers: ";
    if (!(std::cin >> a >> b)) {
        std::cerr << "Input error\n";
        return;
    }
    long long sum = static_cast<long long>(a) + b;
    std::cout << "First number: " << a << '\n'
              << "Second number: " << b << '\n'
              << "Sum: " << sum << '\n';
    if (a < b) std::cout << "The first number is smaller\n";
    else if (a > b) std::cout << "The first number is greater\n";
    else std::cout << "The numbers are equal\n";
}

void sumAndCount() {
    int count = 0;
    std::cout << "Number of elements: ";
    if (!(std::cin >> count) || count < 0) {
        std::cerr << "Invalid element count\n";
        return;
    }
    long long sum = 0;
    int negativeCount = 0, zeroCount = 0;
    for (int i = 0; i < count; ++i) {
        int value = 0;
        if (!(std::cin >> value)) {
            std::cerr << "Invalid element\n";
            return;
        }
        sum += value;
        if (value < 0) ++negativeCount;
        if (value == 0) ++zeroCount;
    }
    std::cout << "Sum: " << sum << '\n'
              << "Negative elements: " << negativeCount << '\n'
              << "Zero elements: " << zeroCount << '\n';
}

void sumUntilZero() {
    long long sum = 0;
    while (true) {
        int value = 0;
        if (!(std::cin >> value)) {
            std::cerr << "Input error before terminating zero\n";
            return;
        }
        if (value == 0) break;
        sum += value;
    }
    std::cout << "Sum: " << sum << '\n';
}

void printTypeLimits() {
    std::cout << "int minimum: " << std::numeric_limits<int>::min() << '\n'
              << "int maximum: " << std::numeric_limits<int>::max() << '\n';
    if constexpr (std::numeric_limits<long long>::digits >
                  std::numeric_limits<int>::digits) {
        int maximum = std::numeric_limits<int>::max();
        long long result = static_cast<long long>(maximum) + 1;
        std::cout << "int maximum plus one: " << result << '\n';
    } else {
        std::cout << "long long is not wider than int\n";
    }
}

int main() {
    readAndCompareTwoNumbers();

    printSign(-5);
    printSign(0);
    printSign(12);
    describeCharacter('7');
    describeCharacter('+');
    describeCharacter('-');
    describeCharacter('x');

    char symbol = '\0';
    std::cin.get(symbol);

    const char c = '5';
    const bool outsideDigits = c < '0' || c > '9';
    const bool insideDigits = c >= '0' && c <= '9';
    const bool impossibleCondition = c < '0' && c > '9';
    std::cout << std::boolalpha
              << outsideDigits << ' ' << insideDigits << ' '
              << impossibleCondition << '\n';

    sumAndCount();
    sumUntilZero();

    int a = 10, b = 20;
    long long first = a + b;
    long long second = static_cast<long long>(a) + b;
    std::cout << first << ' ' << second << '\n';

    printTypeLimits();
    return 0;
}
