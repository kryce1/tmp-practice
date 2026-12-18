#include "check.hpp"

#include <cstdint>
#include <limits>

extern "C" {
std::int64_t my_abs(std::int64_t x);
std::int64_t max3(std::int64_t a, std::int64_t b, std::int64_t c);
std::uint64_t gcd(std::uint64_t a, std::uint64_t b);
int checked_add(std::int64_t a, std::int64_t b, std::int64_t* out);
std::uint64_t t3_var(std::uint64_t n);
}

int main() {
    CheckState checks;
    checks.equal("my_abs negative", my_abs(-19), 19);
    checks.equal("my_abs minimum", my_abs(std::numeric_limits<std::int64_t>::min()),
                 std::numeric_limits<std::int64_t>::min());
    checks.equal("max3", max3(-12, 31, 7), 31);
    checks.equal("max3 all negative", max3(-12, -31, -7), -7);
    checks.equalUnsigned("gcd", gcd(84, 30), 6);
    checks.equalUnsigned("gcd with zero", gcd(0, 9), 9);

    std::int64_t result = 0;
    checks.equal("checked_add success", checked_add(5, 7, &result), 1);
    checks.equal("checked_add value", result, 12);
    result = 77;
    checks.equal("checked_add overflow",
                 checked_add(std::numeric_limits<std::int64_t>::max(), 1, &result),
                 0);
    checks.equal("checked_add keeps output", result, 77);

    checks.equalUnsigned("factorial zero", t3_var(0), 1);
    checks.equalUnsigned("factorial five", t3_var(5), 120);
    checks.equalUnsigned("factorial twenty", t3_var(20),
                         2432902008176640000ULL);
    checks.equalUnsigned("factorial overflow", t3_var(21), 0);
    return checks.finish();
}
