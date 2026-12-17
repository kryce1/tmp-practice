#pragma once

#include "search.hpp"

#include <cstdint>
#include <filesystem>
#include <string>
#include <vector>

struct ScanHit {
    std::string path;
    std::vector<std::uint64_t> offsets;
};

struct ScanStats {
    std::uint64_t filesChecked = 0;
    std::uint64_t infectedFiles = 0;
    std::uint64_t occurrences = 0;
    std::uint64_t errors = 0;
    std::uint64_t inputFiles = 0;
    std::uint64_t inputBytes = 0;
};

class Scanner {
public:
    Scanner(std::string signature, int maxDepth,
            std::uint64_t maxEntrySize = 256ULL * 1024ULL * 1024ULL,
            bool listEntries = false, bool listFiles = false);

    void scanPath(const std::filesystem::path& path);
    const std::vector<ScanHit>& hits() const noexcept { return hits_; }
    const ScanStats& stats() const noexcept { return stats_; }
    const std::vector<std::string>& errors() const noexcept { return errors_; }

private:
    std::string signature_;
    int maxDepth_;
    std::uint64_t maxEntrySize_;
    bool listEntries_;
    bool listFiles_;
    std::vector<ScanHit> hits_;
    ScanStats stats_;
    std::vector<std::string> errors_;

    void scanRegularFile(const std::filesystem::path& path,
                         const std::string& displayPath);
    void scanZipFile(const std::filesystem::path& path,
                     const std::string& displayPath, int depth);
    void scanZipMemory(const Bytes& archive, const std::string& displayPath,
                       int depth);
    void scanData(const Bytes& data, const std::string& displayPath);
    void reportError(const std::string& message);
    static bool isZip(const Bytes& data);
};
