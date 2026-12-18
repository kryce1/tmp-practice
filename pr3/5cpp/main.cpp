#include <cmath>
#include <filesystem>
#include <iostream>
#include <string>

#ifdef _WIN32
#include <windows.h>
using LibraryHandle = HMODULE;
#else
#include <dlfcn.h>
using LibraryHandle = void*;
#endif

using IntArrayFunction = int (*)(const int*, int);
using AverageFunction = double (*)(const int*, int);
using VersionFunction = const char* (*)();

LibraryHandle loadLibrary(const std::string& path) {
#ifdef _WIN32
    return LoadLibraryA(path.c_str());
#else
    return dlopen(path.c_str(), RTLD_NOW);
#endif
}

void* findFunction(LibraryHandle library, const char* name) {
#ifdef _WIN32
    return reinterpret_cast<void*>(GetProcAddress(library, name));
#else
    return dlsym(library, name);
#endif
}

void closeLibrary(LibraryHandle library) {
#ifdef _WIN32
    FreeLibrary(library);
#else
    dlclose(library);
#endif
}

std::string loaderError() {
#ifdef _WIN32
    return "Windows error " + std::to_string(GetLastError());
#else
    const char* error = dlerror();
    return error == nullptr ? "unknown loader error" : error;
#endif
}

int main(int argc, char* argv[]) {
    const std::filesystem::path executable =
        std::filesystem::absolute(argv[0]);
#ifdef _WIN32
    const std::string defaultName = "Statistics.dll";
#else
    const std::string defaultName = "Statistics.dylib";
#endif
    const std::string libraryPath = argc == 2
        ? argv[1]
        : (executable.parent_path() / defaultName).string();

    LibraryHandle library = loadLibrary(libraryPath);
    if (library == nullptr) {
        std::cerr << "Cannot load Statistics library: "
                  << loaderError() << '\n';
        return 1;
    }

    auto sum = reinterpret_cast<IntArrayFunction>(
        findFunction(library, "stats_sum"));
    auto average = reinterpret_cast<AverageFunction>(
        findFunction(library, "stats_average"));
    auto positive = reinterpret_cast<IntArrayFunction>(
        findFunction(library, "stats_count_positive"));
    auto negative = reinterpret_cast<IntArrayFunction>(
        findFunction(library, "stats_count_negative"));
    auto version = reinterpret_cast<VersionFunction>(
        findFunction(library, "stats_version"));

    bool functionsReady = true;
    if (sum == nullptr) {
        std::cerr << "Missing: stats_sum\n";
        functionsReady = false;
    }
    if (average == nullptr) {
        std::cerr << "Missing: stats_average\n";
        functionsReady = false;
    }
    if (positive == nullptr) {
        std::cerr << "Missing: stats_count_positive\n";
        functionsReady = false;
    }
    if (negative == nullptr) {
        std::cerr << "Missing: stats_count_negative\n";
        functionsReady = false;
    }
    if (version == nullptr) {
        std::cerr << "Missing: stats_version\n";
        functionsReady = false;
    }
    if (!functionsReady) {
        closeLibrary(library);
        return 1;
    }

    const int values[] = {12, -4, 0, 7, -9, 15, 3, -1, 8, 0};
    constexpr int size = static_cast<int>(sizeof(values) / sizeof(values[0]));

    std::cout << version() << '\n';
    std::cout << "Data:";
    for (const int value : values) {
        std::cout << ' ' << value;
    }
    std::cout << '\n';
    std::cout << "Sum: " << sum(values, size) << '\n';
    std::cout << "Average: " << average(values, size) << '\n';
    std::cout << "Positive: " << positive(values, size) << '\n';
    std::cout << "Negative: " << negative(values, size) << '\n';

    const int zeros[] = {0, 0, 0};
    const int negatives[] = {-4, -8, -1};
    if (sum(nullptr, 0) != 0 ||
        !std::isnan(average(nullptr, 0)) ||
        positive(zeros, 3) != 0 ||
        negative(zeros, 3) != 0 ||
        negative(negatives, 3) != 3) {
        std::cerr << "Validation checks failed\n";
        closeLibrary(library);
        return 1;
    }

    closeLibrary(library);
    return 0;
}
