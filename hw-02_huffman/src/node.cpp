#include "node.hpp"

namespace MyNode {

    node::~node() = default;

    node::node(char symbol, uint64_t count, std::unique_ptr<node> left, std::unique_ptr<node> right) {
        symbol_ = symbol;
        count_ = count;
        left_ = std::move(left);
        right_ = std::move(right);
    }

    node *node::get_right() const {
        return right_.get();
    }

    node *node::get_left() const {
        return left_.get();
    }

    char node::get_symbol() const {
        return symbol_;
    }

    uint64_t node::get_count() const {
        return count_;
    }

}
