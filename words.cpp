#include "Dictionary.hpp"
#include <cctype>
#include <iostream>
#include <limits>
int main(int argc, char** argv) {
    const bool unique = argc == 2 && std::string(argv[1]) == "--unique";
    if (argc > 2 || (argc == 2 && !unique)) {
        std::cerr << "usage: words [--unique] < text\n"; return 2;
    }
    Dictionary d;
    std::string word;
    auto flush = [&] {
        if (word.empty()) return;
        const int count = d.contains(word) ? d.get(word) : 0;
        if (count == std::numeric_limits<int>::max()) throw std::overflow_error("word count exceeds int");
        d.set(word, count + 1);
        word.clear();
    };
    try {
        for (char c; std::cin.get(c); ) {
            const auto ch = static_cast<unsigned char>(c);
            if (std::isalnum(ch)) word.push_back(static_cast<char>(std::tolower(ch)));
            else flush();
        }
        if (std::cin.bad()) throw std::runtime_error("could not read input");
        flush();
        for (const auto& [k,v] : d.entries()) {
            std::cout << k;
            if (!unique) std::cout << '\t' << v;
            std::cout << '\n';
        }
        return std::cout ? 0 : 1;
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n'; return 1;
    }
}
