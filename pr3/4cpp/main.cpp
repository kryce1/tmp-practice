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

using RectangleAreaFunction = double (*)(double, double);
using CircleAreaFunction = double (*)(double);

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

std::string libraryError() {
#ifdef _WIN32
    return "Windows error " + std::to_string(GetLastError());
#else
    const char* error = dlerror();
    return error == nullptr ? "unknown loader error" : error;
#endif
}

bool readNumber(const std::string& prompt, double& value) {
    std::cout << prompt;
    if (!(std::cin >> value) || !std::isfinite(value)) {
        std::cerr << "Invalid numeric input\n";
        return false;
    }
    if (value < 0.0) {
        std::cerr << "Dimensions must not be negative\n";
        return false;
    }
    return true;
}

int main(int argc, char* argv[]) {
    const std::filesystem::path executable =
        std::filesystem::absolute(argv[0]);
#ifdef _WIN32
    const std::string defaultName = "Geometry.dll";
#else
    const std::string defaultName = "Geometry.dylib";
#endif

    std::string libraryPath = (executable.parent_path() / defaultName).string();
    std::string shape;
    double first = 0.0;
    double second = 0.0;

    if (argc == 1) {
        std::cout << "1 - Rectangle\n2 - Circle\nChoice: ";
        int choice = 0;
        if (!(std::cin >> choice) || (choice != 1 && choice != 2)) {
            std::cerr << "Invalid figure choice\n";
            return 1;
        }
        shape = choice == 1 ? "rectangle" : "circle";
        if (!readNumber("Enter radius or width: ", first)) {
            return 1;
        }
        if (shape == "rectangle" &&
            !readNumber("Enter height: ", second)) {
            return 1;
        }
    } else {
        const bool firstArgumentIsShape =
            std::string(argv[1]) == "rectangle" ||
            std::string(argv[1]) == "circle";
        const int shapeIndex = firstArgumentIsShape ? 1 : 2;
        const int firstIndex = shapeIndex + 1;
        const bool hasCustomLibrary = !firstArgumentIsShape;
        const int expectedArguments =
            hasCustomLibrary
                ? (std::string(argv[shapeIndex]) == "rectangle" ? 5 : 4)
                : (std::string(argv[shapeIndex]) == "rectangle" ? 4 : 3);
        if (argc != expectedArguments) {
            std::cerr << "Usage: task4_client [library] shape first [second]\n";
            return 2;
        }
        if (hasCustomLibrary) {
            libraryPath = argv[1];
        }
        shape = argv[shapeIndex];
        try {
            first = std::stod(argv[firstIndex]);
            second = shape == "rectangle"
                ? std::stod(argv[firstIndex + 1])
                : 0.0;
        } catch (...) {
            std::cerr << "Invalid numeric input\n";
            return 1;
        }
        if (shape != "rectangle" && shape != "circle") {
            std::cerr << "Shape must be rectangle or circle\n";
            return 2;
        }
        if (!std::isfinite(first) || !std::isfinite(second) ||
            first < 0.0 || second < 0.0) {
            std::cerr << "Dimensions must not be negative and must be numeric\n";
            return 1;
        }
    }

    LibraryHandle library = loadLibrary(libraryPath);
    if (library == nullptr) {
        std::cerr << "Cannot load Geometry library: " << libraryError() << '\n';
        return 1;
    }

    auto rectangle = reinterpret_cast<RectangleAreaFunction>(
        findFunction(library, "rectangle_area"));
    auto circle = reinterpret_cast<CircleAreaFunction>(
        findFunction(library, "circle_area"));
    if (rectangle == nullptr || circle == nullptr) {
        std::cerr << "Required exported function is missing\n";
        closeLibrary(library);
        return 1;
    }

    const double result = shape == "rectangle"
        ? rectangle(first, second)
        : circle(first);
    if (std::isnan(result)) {
        std::cerr << "Area calculation failed\n";
        closeLibrary(library);
        return 1;
    }
    std::cout << "Area: " << result << '\n';
    closeLibrary(library);
    return 0;
}
