#include <gtest/gtest.h>

#include <cstdint>
#include <map>
#include <vector>

#include "tree.hpp"

namespace {
    bool is_prefix(const std::vector<bool> &prefix, const std::vector<bool> &code) {
        if (prefix.size() > code.size()) {
            return false;
        }
        for (std::size_t i = 0; i < prefix.size(); ++i) {
            if (prefix[i] != code[i]) {
                return false;
            }
        }
        return true;
    }
}

TEST(Tree, CreatesCodeForEverySymbol) {
    std::map<char, uint64_t> counts{{'a', 5}, {'b', 2}, {'c', 1}};

    MyNodeTree::tree tree(counts);
    const auto &codes = tree.get_symbol_code_map();

    EXPECT_EQ(tree.get_symbol_count(), 3u);
    EXPECT_EQ(codes.size(), 3u);
    EXPECT_TRUE(codes.count('a'));
    EXPECT_TRUE(codes.count('b'));
    EXPECT_TRUE(codes.count('c'));
}

TEST(Tree, GivesSingleSymbolOneBitCode) {
    std::map<char, uint64_t> counts{{'x', 7}};

    MyNodeTree::tree tree(counts);
    const std::vector<bool> expected{true};

    EXPECT_EQ(tree.get_code_of_symbol('x'), expected);
}

TEST(Tree, CodesArePrefixFree) {
    std::map<char, uint64_t> counts{{'a', 5}, {'b', 7}, {'c', 10}, {'d', 15}};

    MyNodeTree::tree tree(counts);
    const auto &codes = tree.get_symbol_code_map();

    for (auto it1 = codes.begin(); it1 != codes.end(); ++it1) {
        for (auto it2 = codes.begin(); it2 != codes.end(); ++it2) {
            if (it1 == it2) {
                continue;
            }
            EXPECT_FALSE(is_prefix(it1->second, it2->second));
        }
    }
}
