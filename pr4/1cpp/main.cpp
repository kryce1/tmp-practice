#include <cstdint>
#include <cstdio>

int add(int a, int b) {
    return a + b;
}

std::int64_t mul_add(std::int64_t a, std::int64_t b, std::int64_t c) {
    return a * b + c;
}

int max_of(int a, int b) {
    if (a > b) {
        return a;
    }
    return b;
}

int sum_to(int n) {
    int sum = 0;
    for (int i = 1; i <= n; ++i) {
        sum += i;
    }
    return sum;
}

int main() {
    const std::int32_t x = 0x11223344;
    const std::int32_t m = -1;
    const std::uint8_t u = 200;
    const std::int8_t v = static_cast<std::int8_t>(u);
    const int r1 = add(2, 3);
    const std::int64_t r2 = mul_add(6, 7, 100);
    const int r3 = max_of(-5, 4);
    const int r4 = sum_to(10);

    std::printf("x=%d m=%d u=%u v=%d\n", x, m, u, v);
    std::printf("add=%d mul_add=%lld max_of=%d sum_to=%d\n",
                r1, static_cast<long long>(r2), r3, r4);
    return 0;
}
