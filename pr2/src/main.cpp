#include "scanner.hpp"

#include <chrono>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>

namespace fs = std::filesystem;

struct Options {
    fs::path path;
    std::string signature = "TMP{VIRUS}";
    int depth = 3;
    std::string report;
    bool listEntries = false;
    bool listFiles = false;
    bool help = false;
};

void printHelp() {
    std::cout
        << "Usage: sigscan <path> [--sig STRING] [--depth N]"
           " [--report FILE]\n"
        << "Scan a file, directory or ZIP archive for an exact byte signature.\n"
        << "  --sig STRING   signature (default: TMP{VIRUS})\n"
        << "  --depth N      maximum nested ZIP depth (default: 3)\n"
        << "  --report FILE  write semicolon-separated CSV report\n"
        << "  --list         print ZIP entries (size, compressed size, method)\n"
        << "  --list-files   print files and sizes while scanning a directory\n"
        << "  -h, --help     show this help\n";
}

bool parseInt(const std::string& text, int& value) {
    try {
        std::size_t used = 0;
        const int parsed = std::stoi(text, &used);
        if (used != text.size()) {
            return false;
        }
        value = parsed;
        return true;
    } catch (...) {
        return false;
    }
}

bool parseOptions(int argc, char* argv[], Options& options) {
    if (argc < 2) {
        return false;
    }
    for (int i = 1; i < argc; ++i) {
        const std::string arg = argv[i];
        if (arg == "-h" || arg == "--help") {
            options.help = true;
            continue;
        }
        if (arg == "--list") {
            options.listEntries = true;
            continue;
        }
        if (arg == "--list-files") {
            options.listFiles = true;
            continue;
        }
        if (arg == "--sig" || arg == "--depth" || arg == "--report") {
            if (i + 1 >= argc) {
                return false;
            }
            const std::string value = argv[++i];
            if (arg == "--sig") {
                options.signature = value;
            } else if (arg == "--report") {
                options.report = value;
            } else if (!parseInt(value, options.depth) || options.depth < 0) {
                return false;
            }
            continue;
        }
        if (!arg.empty() && arg[0] == '-') {
            return false;
        }
        if (!options.path.empty()) {
            return false;
        }
        options.path = arg;
    }
    return options.help || (!options.path.empty() && !options.signature.empty());
}

bool writeReport(const std::string& path, const std::vector<ScanHit>& hits) {
    std::ofstream out(path);
    if (!out) {
        return false;
    }
    out << "path;offsets\n";
    for (const auto& hit : hits) {
        out << hit.path << ';';
        for (std::size_t i = 0; i < hit.offsets.size(); ++i) {
            if (i != 0) {
                out << ' ';
            }
            out << hit.offsets[i];
        }
        out << '\n';
    }
    return true;
}

int main(int argc, char* argv[]) {
    Options options;
    if (!parseOptions(argc, argv, options)) {
        printHelp();
        return 2;
    }
    if (options.help) {
        printHelp();
        return options.path.empty() ? 0 : 0;
    }

    const auto started = std::chrono::steady_clock::now();
    Scanner scanner(options.signature, options.depth,
                    256ULL * 1024ULL * 1024ULL,
                    options.listEntries, options.listFiles);
    scanner.scanPath(options.path);

    for (const auto& error : scanner.errors()) {
        std::cerr << "ERROR: " << error << '\n';
    }
    for (const auto& hit : scanner.hits()) {
        std::cout << hit.path << " : ";
        for (std::size_t i = 0; i < hit.offsets.size(); ++i) {
            if (i != 0) {
                std::cout << ' ';
            }
            std::cout << hit.offsets[i];
        }
        std::cout << '\n';
    }

    if (!options.report.empty() &&
        !writeReport(options.report, scanner.hits())) {
        std::cerr << "ERROR: cannot write report: " << options.report << '\n';
        return 2;
    }

    const auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::steady_clock::now() - started).count();
    const auto& st = scanner.stats();
    std::cout << "Files checked: " << st.filesChecked << '\n'
              << "Infected files: " << st.infectedFiles << '\n'
              << "Occurrences: " << st.occurrences << '\n'
              << "Errors: " << st.errors << '\n'
              << "Input files: " << st.inputFiles << '\n'
              << "Input bytes: " << st.inputBytes << '\n'
              << "Time (ms): " << elapsed << '\n';
    if (st.errors != 0) {
        return 2;
    }
    return st.infectedFiles == 0 ? 0 : 1;
}
