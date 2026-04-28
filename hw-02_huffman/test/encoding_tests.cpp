#include <gtest/gtest.h>

#include <sstream>

#include "encoding.hpp"

namespace {
    std::stringstream make_stream(const std::string &text) {
        return std::stringstream(text, std::ios::in | std::ios::out | std::ios::binary);
    }
}

TEST(Encoder, HandlesEmptyInput) {
    auto input = make_stream("");
    std::stringstream output(std::ios::in | std::ios::out | std::ios::binary);

    MyEncoder::encoder encoder(&input, &output);

    EXPECT_EQ(encoder.get_read_text_length(), 0u);
    EXPECT_EQ(encoder.get_encoded_text_length(), 0u);
    EXPECT_EQ(encoder.get_header_length(), 17u);
}

TEST(Encoder, CalculatesSingleSymbolStats) {
    auto input = make_stream("aaaa");
    std::stringstream output(std::ios::in | std::ios::out | std::ios::binary);

    MyEncoder::encoder encoder(&input, &output);

    EXPECT_EQ(encoder.get_read_text_length(), 4u);
    EXPECT_EQ(encoder.get_encoded_text_length(), 1u);
    EXPECT_EQ(encoder.get_header_length(), 20u);
}

TEST(Encoder, WritesArchiveWithExpectedTotalSize) {
    auto input = make_stream("ab");
    std::stringstream output(std::ios::in | std::ios::out | std::ios::binary);

    MyEncoder::encoder encoder(&input, &output);
    encoder.write();

    EXPECT_EQ(encoder.get_read_text_length(), 2u);
    EXPECT_EQ(encoder.get_encoded_text_length(), 1u);
    EXPECT_EQ(encoder.get_header_length(), 23u);
    EXPECT_EQ(output.str().size(), encoder.get_header_length() + encoder.get_encoded_text_length());
}
