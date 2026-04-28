#include <gtest/gtest.h>

#include <sstream>
#include <vector>

#include "binary_io.hpp"

TEST(BinaryIOWriter, PacksBitsIntoSingleByte) {
    std::stringstream stream(std::ios::in | std::ios::out | std::ios::binary);
    BinaryIO::writer writer(&stream);

    writer.write(true);
    writer.write(false);
    writer.write(true);
    writer.write_buffer();

    const std::string data = stream.str();
    ASSERT_EQ(data.size(), 1u);
    EXPECT_EQ(static_cast<unsigned char>(data[0]), 0b10100000);
}

TEST(BinaryIOReader, ReadsBitsFromMostSignificantToLeastSignificant) {
    std::stringstream stream(std::string(1, static_cast<char>(0b10100000)),
                             std::ios::in | std::ios::out | std::ios::binary);
    BinaryIO::reader reader(&stream);

    EXPECT_TRUE(reader.read_bit());
    EXPECT_FALSE(reader.read_bit());
    EXPECT_TRUE(reader.read_bit());
    EXPECT_FALSE(reader.read_bit());
}

TEST(BinaryIO, WritesAndReadsFixedWidthNumber) {
    std::stringstream stream(std::ios::in | std::ios::out | std::ios::binary);
    BinaryIO::writer writer(&stream);

    writer.write(0xAB, 1);
    writer.write_buffer();

    BinaryIO::reader reader(&stream);
    std::vector<bool> bits = reader.read_bits(8);
    const std::vector<bool> expected{true, false, true, false, true, false, true, true};

    EXPECT_EQ(bits, expected);
}
