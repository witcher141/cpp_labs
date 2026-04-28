#include <gtest/gtest.h>

#include <vector>

#include "argument_parser.hpp"
#include "my_exception.hpp"

namespace {
    std::vector<char *> make_args(std::initializer_list<const char *> args) {
        std::vector<char *> result;
        result.reserve(args.size());
        for (const char *arg: args) {
            result.push_back(const_cast<char *>(arg));
        }
        return result;
    }
}

TEST(Parser, ParsesShortFlagsInAnyOrder) {
    auto args = make_args({"huffman", "-o", "out.bin", "-c", "-f", "in.txt"});

    MyParser::parser parser(static_cast<int>(args.size()), args.data());

    EXPECT_EQ(parser.get_operation_type_(), 'c');
    EXPECT_EQ(parser.get_from_file(), "in.txt");
    EXPECT_EQ(parser.get_to_file(), "out.bin");
}

TEST(Parser, ParsesLongFileAndOutputFlags) {
    auto args = make_args({"huffman", "-u", "--output", "out.txt", "--file", "archive.bin"});

    MyParser::parser parser(static_cast<int>(args.size()), args.data());

    EXPECT_EQ(parser.get_operation_type_(), 'u');
    EXPECT_EQ(parser.get_from_file(), "archive.bin");
    EXPECT_EQ(parser.get_to_file(), "out.txt");
}

TEST(Parser, ThrowsOnWrongArgumentCount) {
    auto args = make_args({"huffman", "-c", "-f", "in.txt"});

    EXPECT_THROW({
        MyParser::parser parser(static_cast<int>(args.size()), args.data());
        (void)parser;
    }, MyException::my_exception);
}

TEST(Parser, ThrowsOnUnknownFlag) {
    auto args = make_args({"huffman", "-x", "-f", "in.txt", "-o", "out.bin"});

    EXPECT_THROW({
        MyParser::parser parser(static_cast<int>(args.size()), args.data());
        (void)parser;
    }, MyException::my_exception);
}
