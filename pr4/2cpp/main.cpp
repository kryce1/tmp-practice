#include "check.hpp"

#include <cstdint>

extern "C" {
std::int64_t sum3(std::int64_t a, std::int64_t b, std::int64_t c);
std::int64_t mul10(std::int64_t x);
std::uint64_t low32(std::uint64_t x);
std::int64_t sext32(std::int32_t x);
std::int64_t poly(std::int64_t x);
}

int main() {
    CheckState checks;
    checks.equal("sum3", sum3(10, -3, 8), 15);
    checks.equal("mul10 positive", mul10(7), 70);
    checks.equal("mul10 negative", mul10(-4), -40);
    checks.equalUnsigned("low32",
                         low32(0x12345678abcdef01ULL),
                         0xabcdef01ULL);
    checks.equal("sext32", sext32(-42), -42);
    checks.equal("poly positive", poly(2), 9);
    checks.equal("poly negative", poly(-3), 49);
    return checks.finish();
}
