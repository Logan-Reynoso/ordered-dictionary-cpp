#include "Dictionary.hpp"
#include <algorithm>
#include <cassert>
#include <iostream>
#include <map>
#include <random>

int main() {
    std::mt19937 rng(808u);
    for (int trial = 0; trial < 10; ++trial) {
        Dictionary d;
        std::map<std::string,int> ref;
        for (int i = 0; i < 1600; ++i) {
            const auto k = std::to_string(rng() % 241);
            if (rng() % 3 == 0) {
                const bool removed = d.remove(k);
                assert(removed == (ref.erase(k) != 0));
            } else {
                const auto v = static_cast<int>(rng() % 8000);
                d.set(k,v); ref[k] = v;
                assert(d.get(k) == v);
            }
            d.verify();
            const std::vector<std::pair<std::string,int>> expected(ref.begin(),ref.end());
            assert(d.entries() == expected);
        }
        Dictionary copy = d;
        assert(copy.entries() == d.entries());
        copy.clear();
        assert(copy.size() == 0 && d.size() == ref.size());
        copy = d;
        assert(copy.entries() == d.entries());
    }
    Dictionary d;
    for (int i = 0; i < 4000; ++i) d.set(std::to_string(i + 1000), i);
    auto ordered = d.entries();
    auto rev = ordered; std::reverse(rev.begin(),rev.end());
    assert(d.entries(true) == rev);
    for (const auto& e : ordered) { assert(d.remove(e.first)); d.verify(); }
    assert(d.size() == 0);
    try { static_cast<void>(d.get("absent")); assert(false); } catch (const std::out_of_range&) {}
    std::cout << "Passed: 16,000 map comparisons; 4,000 ordered deletions; copy and traversal\n";
}
