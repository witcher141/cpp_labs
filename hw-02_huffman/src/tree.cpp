#include "tree.hpp"

namespace MyNodeTree {

    namespace {
        std::unique_ptr<MyNode::node> create_tree(std::map<char, uint64_t> &data) {
            std::multimap<uint64_t, std::unique_ptr<MyNode::node>> nodes{};

            try {
                for (auto [symbol, count]: data) {
                    nodes.emplace(count, std::make_unique<MyNode::node>(symbol, count, nullptr, nullptr));
                }

                while (nodes.size() > 1) {
                    auto first = nodes.begin();
                    auto left = std::move(first->second);
                    nodes.erase(first);

                    auto second = nodes.begin();
                    auto right = std::move(second->second);
                    nodes.erase(second);

                    uint64_t count = left->get_count() + right->get_count();
                    nodes.emplace(count, std::make_unique<MyNode::node>(' ', count, std::move(left), std::move(right)));
                }
            } catch (std::bad_alloc &e) {
                throw MyException::my_exception("Error: can`t allocate new node in creation Huffman tree");
            }

            if (nodes.empty())
                return nullptr;

            return std::move(nodes.begin()->second);
        }

    }

    tree::tree(std::map<char, uint64_t> symbols_count_) {
        root_ = create_tree(symbols_count_);
        std::vector<bool> init;
        code_symbols(root_.get(), init);
    }


    tree::~tree() = default;

    void tree::code_symbols(MyNode::node *node, std::vector<bool> &code) {

        if (node == nullptr)
            return;

        if (node->get_left() == nullptr && node->get_right() == nullptr) {
            if (code.empty())
                symbol_code_[node->get_symbol()] = std::vector<bool>{true};
            else
                symbol_code_[node->get_symbol()] = code;
        }

        std::vector<bool> left_value = code;
        std::vector<bool> right_value = code;

        left_value.push_back(false);
        right_value.push_back(true);

        code_symbols(node->get_left(), left_value);
        code_symbols(node->get_right(), right_value);

    }

    std::vector<bool> &tree::get_code_of_symbol(char symbol) {
        if (symbol_code_.find(symbol) == symbol_code_.end())
            throw MyException::my_exception("Error: can`t find requested symbol ");
        return symbol_code_[symbol];
    }

    uint8_t tree::get_symbol_count() const {
        return symbol_code_.size();
    }

    const std::map<char, std::vector<bool>> &tree::get_symbol_code_map() const {
        return symbol_code_;
    }
}
