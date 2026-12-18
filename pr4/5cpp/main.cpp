#include "check.hpp"

#include <cstdint>
#include <string>

extern "C" {
std::uint64_t fact_rec(std::uint64_t n);
std::int64_t apply_sum(const std::int32_t* data, std::size_t n,
                       std::int64_t (*function)(std::int32_t));
std::uint32_t hash_v(const std::uint8_t* data, std::size_t n);
int check_integrity(const std::uint8_t* data, std::size_t n,
                    std::uint32_t expected);
}

int tamperCalls = 0;
std::uint32_t lastActual = 0;
std::uint32_t lastExpected = 0;

extern "C" std::int64_t square_value(std::int32_t value) {
    return static_cast<std::int64_t>(value) * value;
}

extern "C" void on_tamper(std::uint32_t actual, std::uint32_t expected) {
    ++tamperCalls;
    lastActual = actual;
    lastExpected = expected;
}

std::uint32_t djb2(const std::uint8_t* data, std::size_t n) {
    std::uint32_t value = 5381;
    for (std::size_t i = 0; i < n; ++i) {
        value = value * 33U + data[i];
    }
    return value;
}

int main() {
    CheckState checks;
    checks.equalUnsigned("fact_rec zero", fact_rec(0), 1);
    checks.equalUnsigned("fact_rec five", fact_rec(5), 120);

    const std::int32_t values[] = {1, 2, 3, 4};
    checks.equal("apply_sum", apply_sum(values, 4, square_value), 30);

    const std::string message = "100 RUB";
    const auto* bytes =
        reinterpret_cast<const std::uint8_t*>(message.data());
    const std::uint32_t expected = djb2(bytes, message.size());
    checks.equalUnsigned("hash_v", hash_v(bytes, message.size()), expected);
    checks.equal("integrity valid",
                 check_integrity(bytes, message.size(), expected), 1);

    std::string changed = message;
    changed[0] = '9';
    const auto* changedBytes =
        reinterpret_cast<const std::uint8_t*>(changed.data());
    checks.equal("integrity changed",
                 check_integrity(changedBytes, changed.size(), expected), 0);
    checks.equal("tamper callback count", tamperCalls, 1);
    checks.equalUnsigned("tamper actual", lastActual,
                         djb2(changedBytes, changed.size()));
    checks.equalUnsigned("tamper expected", lastExpected, expected);
    return checks.finish();
}
