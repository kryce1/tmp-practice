#include "../src/search.hpp"

#include <algorithm>
#include <filesystem>
#include <fstream>
#include <iostream>

int main(int argc, char* argv[]) {
    const std::string signature = "TMP{VIRUS}";
    std::filesystem::path file;
    std::vector<std::uint64_t> expected;
    bool temporary = false;

    if (argc == 2) {
        file = argv[1];
        expected = {65528, 2113535};
    } else if (argc == 1) {
        file = std::filesystem::temp_directory_path() /
               "sigscan_boundary_test.bin";
        std::vector<unsigned char> data(131100, 'x');
        std::copy(signature.begin(), signature.end(), data.begin() + 65528);
        std::copy(signature.begin(), signature.end(), data.begin() + 131000);
        std::ofstream out(file, std::ios::binary);
        out.write(reinterpret_cast<const char*>(data.data()),
                  static_cast<std::streamsize>(data.size()));
        expected = {65528, 131000};
        temporary = true;
    } else {
        std::cerr << "usage: test_search [file]\n";
        return 2;
    }

    for (const std::size_t blockSize : {std::size_t{7}, std::size_t{10},
                                        std::size_t{11}, std::size_t{4096},
                                        std::size_t{65536}}) {
        const auto actual = findInFile(file, signature, blockSize);
        if (actual != expected) {
            std::cerr << "block " << blockSize << " failed\n";
            return 1;
        }
        std::cout << "block " << blockSize << ": OK\n";
    }
    if (temporary) {
        std::error_code ec;
        std::filesystem::remove(file, ec);
    }
    return 0;
}
