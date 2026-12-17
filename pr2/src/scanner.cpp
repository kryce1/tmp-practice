#include "scanner.hpp"

#include <fstream>
#include <iostream>
#include <miniz.h>
#include <system_error>

namespace fs = std::filesystem;

Scanner::Scanner(std::string signature, int maxDepth,
                 std::uint64_t maxEntrySize, bool listEntries, bool listFiles)
    : signature_(std::move(signature)),
      maxDepth_(maxDepth),
      maxEntrySize_(maxEntrySize),
      listEntries_(listEntries),
      listFiles_(listFiles) {}

bool Scanner::isZip(const Bytes& data) {
    return data.size() >= 4 &&
           data[0] == 'P' && data[1] == 'K' &&
           data[2] == 0x03 && data[3] == 0x04;
}

void Scanner::reportError(const std::string& message) {
    ++stats_.errors;
    errors_.push_back(message);
}

void Scanner::scanPath(const fs::path& path) {
    std::error_code ec;
    if (!fs::exists(path, ec) || ec) {
        reportError("path does not exist: " + path.string());
        return;
    }

    if (fs::is_regular_file(path, ec) && !ec) {
        scanRegularFile(path, path.string());
        return;
    }
    if (!fs::is_directory(path, ec) || ec) {
        reportError("not a regular file or directory: " + path.string());
        return;
    }

    fs::recursive_directory_iterator it(
        path, fs::directory_options::skip_permission_denied, ec);
    fs::recursive_directory_iterator end;
    while (it != end) {
        if (ec) {
            reportError("directory traversal failed: " + ec.message());
            ec.clear();
        }

        const fs::path current = it->path();
        std::error_code fileEc;
        if (it->is_regular_file(fileEc)) {
            scanRegularFile(current, current.string());
        } else if (fileEc) {
            reportError("cannot inspect " + current.string() + ": " +
                        fileEc.message());
        }
        it.increment(ec);
    }
    if (ec) {
        reportError("directory traversal failed: " + ec.message());
    }
}

void Scanner::scanRegularFile(const fs::path& path,
                              const std::string& displayPath) {
    std::error_code sizeEc;
    const auto size = fs::file_size(path, sizeEc);
    if (sizeEc) {
        reportError("cannot get file size: " + path.string() + ": " +
                    sizeEc.message());
    } else {
        ++stats_.inputFiles;
        stats_.inputBytes += size;
        if (listFiles_) {
            std::cout << "FILE " << displayPath << " size=" << size << '\n';
        }
    }

    std::ifstream input(path, std::ios::binary);
    if (!input) {
        reportError("cannot open file: " + path.string());
        return;
    }
    Bytes prefix(4);
    input.read(reinterpret_cast<char*>(prefix.data()), 4);
    const auto count = input.gcount();
    prefix.resize(static_cast<std::size_t>(count));

    if (isZip(prefix)) {
        scanZipFile(path, displayPath, 0);
        return;
    }

    try {
        const auto offsets = findInFile(path, signature_);
        ++stats_.filesChecked;
        if (!offsets.empty()) {
            ++stats_.infectedFiles;
            stats_.occurrences += offsets.size();
            hits_.push_back({displayPath, offsets});
        }
    } catch (const std::exception& ex) {
        reportError(displayPath + ": " + ex.what());
    }
}

void Scanner::scanData(const Bytes& data, const std::string& displayPath) {
    ++stats_.filesChecked;
    const auto offsets = findAll(data, signature_);
    if (!offsets.empty()) {
        ++stats_.infectedFiles;
        stats_.occurrences += offsets.size();
        hits_.push_back({displayPath, offsets});
    }
}

void Scanner::scanZipFile(const fs::path& path,
                          const std::string& displayPath, int depth) {
    std::ifstream input(path, std::ios::binary);
    if (!input) {
        reportError("cannot open archive: " + path.string());
        return;
    }
    Bytes data((std::istreambuf_iterator<char>(input)),
               std::istreambuf_iterator<char>());
    scanZipMemory(data, displayPath, depth);
}

void Scanner::scanZipMemory(const Bytes& archive,
                            const std::string& displayPath, int depth) {
    mz_zip_archive zip{};
    if (!mz_zip_reader_init_mem(&zip, archive.data(), archive.size(), 0)) {
        reportError("cannot read ZIP " + displayPath + ": " +
                    std::string(mz_zip_get_error_string(
                        mz_zip_get_last_error(&zip))));
        return;
    }

    const mz_uint fileCount = mz_zip_reader_get_num_files(&zip);
    for (mz_uint i = 0; i < fileCount; ++i) {
        mz_zip_archive_file_stat st{};
        if (!mz_zip_reader_file_stat(&zip, i, &st)) {
            reportError(displayPath + ": cannot read entry " +
                        std::to_string(i));
            continue;
        }
        if (st.m_is_directory) {
            continue;
        }
        const std::string entryName = st.m_filename;
        const std::string entryPath = displayPath + "!" + entryName;
        if (listEntries_) {
            std::cout << "ENTRY " << entryPath
                      << " size=" << st.m_uncomp_size
                      << " compressed=" << st.m_comp_size
                      << " method=" << st.m_method << '\n';
        }
        if (st.m_uncomp_size > maxEntrySize_) {
            reportError(entryPath + ": uncompressed size exceeds limit");
            continue;
        }

        size_t extractedSize = 0;
        void* raw = mz_zip_reader_extract_to_heap(
            &zip, i, &extractedSize, 0);
        if (raw == nullptr) {
            reportError(entryPath + ": cannot extract ZIP entry");
            continue;
        }
        Bytes data(static_cast<unsigned char*>(raw),
                   static_cast<unsigned char*>(raw) + extractedSize);
        mz_free(raw);

        scanData(data, entryPath);
        if (isZip(data)) {
            if (depth < maxDepth_) {
                scanZipMemory(data, entryPath, depth + 1);
            }
        }
    }
    mz_zip_reader_end(&zip);
}
