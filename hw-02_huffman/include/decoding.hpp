#ifndef HW_02_HUFFMAN_DECODING_HPP
#define HW_02_HUFFMAN_DECODING_HPP

#include <iostream>
#include <vector>
#include <cstdint>
#include <memory>
#include "binary_io.hpp"

namespace MyDecoder {
    class decoder {
    private:
        struct decode_node {
            std::unique_ptr<decode_node> left{};
            std::unique_ptr<decode_node> right{};
            char symbol{};
            bool is_terminal{};
        };

        std::ostream *to_{};

        std::unique_ptr<BinaryIO::reader> reader_;

        uint64_t read_text_length_{};

        uint64_t code_text_length_{};

        uint64_t header_text_length_{};

        uint32_t symbols_count_{};

        std::unique_ptr<decode_node> decode_root_{};

    public:

        explicit decoder(std::istream *from, std::ostream *to);

        ~decoder();

        void write_text();

        uint64_t get_not_codded_text_length() const noexcept;

        uint64_t get_header_length() const noexcept;

        uint64_t get_codded_length() const noexcept;

        friend std::ostream &operator<<(std::ostream &ostream, const decoder &decoder);

    private:

        void decode_header();

        void decode_symbols();

        void add_symbol_code(char symbol, const std::vector<bool> &code);

        char decode_symbol();

    };

    std::ostream &operator<<(std::ostream &ostream, const decoder &decoder);
}

#endif //HW_02_HUFFMAN_DECODING_HPP
