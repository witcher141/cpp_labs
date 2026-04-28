#ifndef LAB_13_ARRAY_NODE_HPP
#define LAB_13_ARRAY_NODE_HPP

#include <cstdint>
#include <memory>

namespace MyNode {

    class node {
    private:
        char symbol_{};
        uint64_t count_{};
        std::unique_ptr<node> left_{};
        std::unique_ptr<node> right_{};

    public:

        node() = default;

        node(char symbol, uint64_t count, std::unique_ptr<node> left, std::unique_ptr<node> right);

        node *get_right() const;

        node *get_left() const;

        char get_symbol() const;

        uint64_t get_count() const;

        ~node();

    };

}

#endif //LAB_13_ARRAY_NODE_HPP
