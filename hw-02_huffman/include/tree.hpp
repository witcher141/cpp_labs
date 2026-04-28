#ifndef HW_02_HUFFMAN_TREE_HPP
#define HW_02_HUFFMAN_TREE_HPP

#include <vector>
#include <map>
#include <cstdint>
#include <memory>
#include "node.hpp"
#include "my_exception.hpp"


namespace MyNodeTree {

    class tree {
    private:

        std::unique_ptr<MyNode::node> root_{};

        std::map<char, std::vector<bool>> symbol_code_{};

    public:

        explicit tree(std::map<char, uint64_t> symbols_count_);

        tree() = default;

        ~tree();

        void code_symbols(MyNode::node *node, std::vector<bool> &code);

        std::vector<bool> &get_code_of_symbol(char symbol);

        uint8_t get_symbol_count() const;

        const std::map<char, std::vector<bool>> &get_symbol_code_map() const;

    };

}

#endif //HW_02_HUFFMAN_TREE_HPP
