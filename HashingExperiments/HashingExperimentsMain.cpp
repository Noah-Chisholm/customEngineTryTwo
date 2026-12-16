#include <cinttypes>
#include <iostream>
#include <vector>
#include <string>
#include <charconv>
#include <unordered_set>
#include <format>

void strLower(std::string& str) {
    for (char& c : str) {
        c = std::tolower(c);
    }
}

void ltrim(std::string& str) {
    str.erase(0, str.find_first_not_of(" \t\n\r\f\v"));
}

void rtrim(std::string& str) {
    str.erase(str.find_last_not_of(" \t\n\r\f\v") + 1);
}

void trim(std::string& str) {
    rtrim(str);
    ltrim(str);
}

void incrementString(std::string& str) {
    for (size_t pos = str.size(); pos > 0;) {
        char& c = str[--pos];

        if (c == 'z') {
            c = 'A';
            return;
        }
        else if (c == 'Z') {
            c = 'a';
            // Carry over to the preceding character.
        }
        else {
            c++;
            return;
        }
    }

    // Every character rolled over.
    str += 'a';
}

template<typename T>
bool stringToNum(const std::string& toExtract, T& toPopulate) {
    T value;
    auto [ptr, error] = std::from_chars(toExtract.data(), toExtract.data() + toExtract.size(), value);

    if (error == std::errc{} && ptr == toExtract.data() + toExtract.size()) {
        toPopulate = value;
        return true;
    }
    return false;
}

uint64_t generateFNVOffset() {
    uint64_t hash = 0;
    constexpr std::string_view HISTORICAL_DEFAULT = "chongo <Landon Curt Noll> /\\../\\";
    std::string inputString;
    std::cout << "Please enter a string to generate an FNV offset basis.\n" << "Historical default: \"" << HISTORICAL_DEFAULT << "\"\n" << "Input: ";
    std::getline(std::cin, inputString);

    if (inputString.empty()) {
        std::cout << "Using historical default.\n";
        inputString = HISTORICAL_DEFAULT;
    }

    constexpr uint64_t FNV_prime = 1099511628211ULL;

    for (unsigned char c : inputString) {
        hash *= FNV_prime;
        hash ^= c;
    }
    std::cout << '\n';
    std::cout << "Decimal: " << hash << '\n';
    std::cout << "Hexadecimal: 0x" << std::hex << hash << std::dec << '\n';
    return hash;
}

uint64_t FNV_1aHash(std::string toHash = "") {
    trim(toHash);
    uint64_t OFFSET_BASIS = 1657729940568214861ULL;
    bool isManual = toHash == "";
    if (isManual) {
        OFFSET_BASIS = generateFNVOffset();
        std::string inputString;
        std::cout << "Please enter a string to hash using the generated FNV offset basis.\n" << "Input: ";
        std::getline(std::cin, inputString);
        if (inputString.empty()) {
            std::cout << "Must not be empty.\n";
            return 0;
        }
        toHash = inputString;
    }


    constexpr uint64_t PRIME = 1099511628211ULL;

    uint64_t hash = OFFSET_BASIS;

    for (unsigned char c : toHash) {
        hash ^= c;
        hash *= PRIME;
    }
    if (isManual) {
        std::cout << '\n';
        std::cout << "Decimal: " << hash << '\n';
        std::cout << "Hexadecimal: 0x" << std::hex << hash << std::dec << '\n';
    }
    return hash;
}

void testOffsetCollisions(size_t maxIterations = 0) {
    std::string toHash = "a";
    size_t count = 0;
    if (maxIterations == 0) {
        std::cout << "Please enter a maxIterations(minimum of 10): ";
        std::string inputString;
        std::getline(std::cin, inputString);
        if (!stringToNum(inputString, maxIterations) || maxIterations < 10) {
            std::cout << "Invalid count! Using default: 10000000\n";
            maxIterations = 10000000;
        }
    }
    std::unordered_set<uint64_t> previous;
    previous.reserve(maxIterations);
    maxIterations = std::max(maxIterations, (size_t)10);
    size_t progressUpdateThreshold = maxIterations / 10;
    size_t totalCollisions = 0;
    std::string maxIterationsStr = std::to_string(maxIterations);
    while (count++ < maxIterations) {
        uint64_t hash = FNV_1aHash(toHash);

        auto [it, inserted] = previous.insert(hash);

        if (!inserted) {
            totalCollisions++;
            std::cout << "Collision detected!\n"
                << "String: " << toHash << '\n'
                << "Hash: " << hash << '\n';
        }

        incrementString(toHash);

        if (count % progressUpdateThreshold == 0) {
            std::cout << std::format("{:.2f}", (float)count / (float)maxIterations * 100.0f) << "% complete - " << std::to_string(count) << " / " << maxIterationsStr << "\nCurrent Iteration: " << toHash << "\n";
        }
    }
    std::cout << "Total collisions: " << std::to_string(totalCollisions);
}

int main() {
    std::string inputString;
    std::cout << "Choices:\n" << "1.) generateFNVOffset\n" << "2.) testOffsetCollisions\n" << "3.) FNV-1aHash\n";
    std::getline(std::cin, inputString);
    strLower(inputString);
    if (inputString == "1" || inputString == "generatefnvoffset") {
        generateFNVOffset();
    }
    else if (inputString == "2" || inputString == "testoffsetcollisions") {
        testOffsetCollisions();
    }
    else if (inputString == "3" || inputString == "fnv-1ahash") {
        FNV_1aHash();
    }
    else {
        std::cout << "Unknown";
    }
}