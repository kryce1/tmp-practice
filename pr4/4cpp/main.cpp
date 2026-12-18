#include "check.hpp"

#include <cstdint>
#include <cstring>

extern "C" {
std::size_t my_strlen(const char* s);
void xor_buf(std::uint8_t* buf, std::size_t n, std::uint8_t key);
void to_hex(const std::uint8_t* src, std::size_t n, char* dst);
std::size_t arr_sum(const std::int32_t* data, std::size_t n);
std::size_t count_byte(const std::uint8_t* data, std::size_t n,
                       std::uint8_t value);
}

int main() {
    CheckState checks;
    checks.equalUnsigned("my_strlen", my_strlen("assembly"), 8);
    checks.equalUnsigned("my_strlen empty", my_strlen(""), 0);

    std::uint8_t data[] = {1, 2, 3, 4, 5};
    xor_buf(data, 5, 0x5a);
    const std::uint8_t expected[] = {0x5b, 0x58, 0x59, 0x5e, 0x5f};
    checks.equal("xor_buf", std::memcmp(data, expected, 5), 0);

    const std::uint8_t bytes[] = {0x00, 0xab, 0x5f, 0xff};
    char hex[9] = {};
    to_hex(bytes, 4, hex);
    checks.text("to_hex", hex, "00ab5fff");

    const std::int32_t numbers[] = {1000000000, 2000000000, 999999997};
    checks.equal("arr_sum", arr_sum(numbers, 3), 3999999997LL);
    checks.equalUnsigned("count_byte", count_byte(bytes, 4, 0xff), 1);
    checks.equalUnsigned("count_byte absent", count_byte(bytes, 4, 0x12), 0);
    return checks.finish();
}
