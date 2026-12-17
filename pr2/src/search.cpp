#include "search.hpp"

#include <algorithm>
#include <functional>
#include <fstream>
#include <stdexcept>

std::vector<std::uint64_t> findAll(
    const Bytes& data,
    const std::string& signature) {
    std::vector<std::uint64_t> result;
    if (signature.empty() || data.size() < signature.size()) {
        return result;
    }

    Bytes needle(signature.begin(), signature.end());
    std::boyer_moore_horspool_searcher searcher(needle.begin(), needle.end());
    auto first = data.begin();
    while (first != data.end()) {
        const auto found = std::search(first, data.end(), searcher);
        if (found == data.end()) {
            break;
        }
        result.push_back(static_cast<std::uint64_t>(found - data.begin()));
        first = found + 1;
    }
    return result;
}

std::vector<std::uint64_t> findInFile(
    const std::filesystem::path& file,
    const std::string& signature,
    std::size_t blockSize) {
    if (signature.empty()) {
        return {};
    }
    if (blockSize == 0) {
        throw std::invalid_argument("block size must be positive");
    }

    std::ifstream input(file, std::ios::binary);
    if (!input) {
        throw std::runtime_error("cannot open file: " + file.string());
    }

    Bytes buffer;
    std::vector<std::uint64_t> result;
    const std::size_t overlap = signature.size() - 1;
    std::uint64_t bufferStart = 0;
    Bytes chunk(blockSize);

    while (true) {
        input.read(reinterpret_cast<char*>(chunk.data()),
                   static_cast<std::streamsize>(chunk.size()));
        const std::streamsize count = input.gcount();
        if (count <= 0) {
            break;
        }

        const std::size_t oldSize = buffer.size();
        const std::uint64_t newDataStart =
            bufferStart + static_cast<std::uint64_t>(oldSize);
        buffer.insert(buffer.end(), chunk.begin(), chunk.begin() + count);

        for (const auto relative : findAll(buffer, signature)) {
            const auto absolute = bufferStart + relative;
            if (absolute + signature.size() > newDataStart) {
                result.push_back(absolute);
            }
        }

        const std::size_t keep = std::min(overlap, buffer.size());
        const std::size_t remove = buffer.size() - keep;
        if (remove != 0) {
            buffer.erase(buffer.begin(),
                         buffer.begin() + static_cast<std::ptrdiff_t>(remove));
            bufferStart += remove;
        }
    }
    return result;
}
