#pragma once

#include <cmath>
#include <cstdint>
#include <iostream>
#include <string>

class CheckState {
public:
    bool equal(const std::string& name, std::int64_t actual,
               std::int64_t expected) {
        if (actual == expected) {
            std::cout << "[ OK ] " << name << '\n';
            ++passed_;
            return true;
        }
        std::cout << "[FAIL] " << name << " expected=" << expected
                  << " actual=" << actual << '\n';
        ++failed_;
        return false;
    }

    bool equalUnsigned(const std::string& name, std::uint64_t actual,
                       std::uint64_t expected) {
        if (actual == expected) {
            std::cout << "[ OK ] " << name << '\n';
            ++passed_;
            return true;
        }
        std::cout << "[FAIL] " << name << '\n';
        ++failed_;
        return false;
    }

    bool near(const std::string& name, double actual, double expected) {
        if (std::fabs(actual - expected) < 1e-9) {
            std::cout << "[ OK ] " << name << '\n';
            ++passed_;
            return true;
        }
        std::cout << "[FAIL] " << name << '\n';
        ++failed_;
        return false;
    }

    bool text(const std::string& name, const std::string& actual,
              const std::string& expected) {
        if (actual == expected) {
            std::cout << "[ OK ] " << name << '\n';
            ++passed_;
            return true;
        }
        std::cout << "[FAIL] " << name << '\n';
        ++failed_;
        return false;
    }

    int finish() const {
        std::cout << passed_ << " of " << passed_ + failed_
                  << " checks passed";
        if (failed_ == 0) {
            std::cout << " - all OK\n";
            return 0;
        }
        std::cout << '\n';
        return 1;
    }

private:
    int passed_ = 0;
    int failed_ = 0;
};
