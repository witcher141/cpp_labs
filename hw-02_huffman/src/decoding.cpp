#include "decoding.hpp"

namespace MyDecoder {

    namespace {
        uint64_t bool_vector_to_uint64t(const std::vector<bool> &data) {
            uint64_t answer = 0;
            for (auto &&i: data) {
                answer *= 2;
                answer += (i ? 1 : 0);
            }
            return answer;
        }

    }

    decoder::decoder(std::istream *from, std::ostream *to) {
        if (!from || !to)
            throw MyException::my_exception("Error: given invalid istream or ostream to decoder");

        try {
            reader_ = std::make_unique<BinaryIO::reader>(from);
            to_ = to;
            decode_root_ = std::make_unique<decode_node>();
            decode_header();
        } catch (...) {
            throw MyException::my_exception("Error: error in decoder constructor");
        }
    }

    decoder::~decoder() = default;

    void decoder::decode_header() {

        auto v1 = reader_->read_bits(64);
        read_text_length_ = bool_vector_to_uint64t(v1);

        auto v2 = reader_->read_bits(64);
        code_text_length_ = bool_vector_to_uint64t(v2);

        auto v3 = reader_->read_bits(8);
        symbols_count_ = static_cast<uint32_t>( bool_vector_to_uint64t(v3)) + 1;

        if (read_text_length_ == 0)
            symbols_count_ = 0;

        header_text_length_ = 2 * 8 + 1;

        decode_symbols();
    }

    void decoder::decode_symbols() {

        for (uint32_t i = 0; i < symbols_count_; ++i) {

            auto v_symbol = reader_->read_bits(8);
            char symbol = static_cast<char>(bool_vector_to_uint64t(v_symbol));

            auto v_code_length = reader_->read_bits(8);
            uint32_t length_in_bits = static_cast<int>(bool_vector_to_uint64t(v_code_length));

            if (length_in_bits == 0)
                throw MyException::my_exception("Error: incorrect length of symbol code");

            uint32_t length_in_bytes = (length_in_bits + 7) / 8;

            auto symbol_code = reader_->read_bits(length_in_bytes * 8);
            symbol_code.resize(length_in_bits);

            header_text_length_ += 2 + length_in_bytes;
            add_symbol_code(symbol, symbol_code);
        }

    }

    void decoder::add_symbol_code(char symbol, const std::vector<bool> &code) {
        decode_node *current = decode_root_.get();

        for (bool bit: code) {
            if (current->is_terminal)
                throw MyException::my_exception("Error: incorrect prefix code in header");

            auto &next = (bit ? current->right : current->left);
            if (!next)
                next = std::make_unique<decode_node>();
            current = next.get();
        }

        if (current->is_terminal || current->left || current->right)
            throw MyException::my_exception("Error: duplicated or incorrect symbol code in header");

        current->symbol = symbol;
        current->is_terminal = true;
    }

    char decoder::decode_symbol() {
        decode_node *current = decode_root_.get();

        while (current != nullptr && !current->is_terminal) {
            bool bit = reader_->read_bit();
            current = (bit ? current->right.get() : current->left.get());
        }

        if (current == nullptr)
            throw MyException::my_exception("Error: wrong symbols`s code in text");

        return current->symbol;
    }

    void decoder::write_text() {
        uint64_t was_symbols = 0;
        while (was_symbols < read_text_length_) {
            to_->put(decode_symbol());
            was_symbols++;
        }
    }

    uint64_t decoder::get_not_codded_text_length() const noexcept {
        return read_text_length_;
    }

    uint64_t decoder::get_header_length() const noexcept {
        return header_text_length_;
    }

    uint64_t decoder::get_codded_length() const noexcept {
        return code_text_length_;
    }

    std::ostream &operator<<(std::ostream &ostream, const decoder &decoder) {
        ostream << decoder.get_codded_length() << std::endl << decoder.get_not_codded_text_length() << std::endl
                << decoder.get_header_length() << std::endl;
        return ostream;
    }

}
