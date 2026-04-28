#include <gtest/gtest.h>

#include <sstream>

#include "encoding.hpp"

TEST(StatisticsOutput, EncoderPrintsOnlyThreeNumbers) {
    std::stringstream input("aaaa", std::ios::in | std::ios::out | std::ios::binary);
    std::stringstream archive(std::ios::in | std::ios::out | std::ios::binary);
    MyEncoder::encoder encoder(&input, &archive);

    std::stringstream output;
    output << encoder;

    EXPECT_EQ(output.str(), "4\n1\n20\n");
}
