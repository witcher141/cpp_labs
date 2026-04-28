#include <gtest/gtest.h>

#include <cstdint>
#include <sstream>

#include "decoding.hpp"
#include "encoding.hpp"

namespace {
    struct EncodingResult {
        std::string archive;
        uint64_t read_size;
        uint64_t encoded_size;
        uint64_t header_size;
    };

    struct DecodingResult {
        std::string text;
        uint64_t decoded_size;
        uint64_t encoded_size;
        uint64_t header_size;
    };

    EncodingResult compress_text(const std::string &text) {
        auto input = std::stringstream(text, std::ios::in | std::ios::out | std::ios::binary);
        auto output = std::stringstream(std::ios::in | std::ios::out | std::ios::binary);
        MyEncoder::encoder encoder(&input, &output);

        encoder.write();
        return {
                output.str(),
                encoder.get_read_text_length(),
                encoder.get_encoded_text_length(),
                encoder.get_header_length()
        };
    }

    DecodingResult decompress_text(const std::string &archive) {
        auto input = std::stringstream(archive, std::ios::in | std::ios::out | std::ios::binary);
        auto output = std::stringstream(std::ios::in | std::ios::out | std::ios::binary);
        MyDecoder::decoder decoder(&input, &output);

        decoder.write_text();
        return {
                output.str(),
                decoder.get_not_codded_text_length(),
                decoder.get_codded_length(),
                decoder.get_header_length()
        };
    }
}

TEST(Decoder, RestoresEmptyText) {
    const EncodingResult encoded = compress_text("");
    const DecodingResult decoded = decompress_text(encoded.archive);

    EXPECT_TRUE(decoded.text.empty());
    EXPECT_EQ(decoded.decoded_size, encoded.read_size);
    EXPECT_EQ(decoded.encoded_size, encoded.encoded_size);
    EXPECT_EQ(decoded.header_size, encoded.header_size);
}

TEST(Decoder, RestoresTextWithRepeatedCharacters) {
    const std::string text = "aaaabbbccd";

    EXPECT_EQ(decompress_text(compress_text(text).archive).text, text);
}

TEST(Decoder, RestoresTextWithAllByteValues) {
    std::string text;
    for (int i = 0; i < 256; ++i) {
        text.push_back(static_cast<char>(i));
    }

    EXPECT_EQ(decompress_text(compress_text(text).archive).text, text);
}
