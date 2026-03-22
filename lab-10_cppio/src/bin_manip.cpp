#include <istream>
#include <ostream>
#include "bin_manip.h"

namespace employee {

    write_le_int32::write_le_int32(std::int32_t value) : value_(value) {}

    std::int32_t write_le_int32::value() const {
        return value_;
    }

    read_le_int32::read_le_int32(std::int32_t& value) : value_(value) {}

    std::int32_t& read_le_int32::value() const {
        return value_;
    }

    write_bool::write_bool(bool value) : value_(value) {}

    bool write_bool::value() const {
        return value_;
    }

    read_bool::read_bool(bool& value) : value_(value) {}

    bool& read_bool::value() const {
        return value_;
    }

    write_c_str::write_c_str(const char* str) : str_(str) {}

    const char* write_c_str::value() const {
        return str_;
    }

    read_c_str::read_c_str(char* buffer, std::size_t buffer_size)
        : buffer_(buffer), buffer_size_(buffer_size) {}

    char* read_c_str::buffer() const {
        return buffer_;
    }

    std::size_t read_c_str::buffer_size() const {
        return buffer_size_;
    }

    std::ostream& operator<<(std::ostream& out, const write_le_int32& value) {
        std::uint32_t x = static_cast<std::uint32_t>(value.value());
        char bytes[4];
        bytes[0] = static_cast<char>(x & 0xFFu);
        bytes[1] = static_cast<char>((x >> 8u) & 0xFFu);
        bytes[2] = static_cast<char>((x >> 16u) & 0xFFu);
        bytes[3] = static_cast<char>((x >> 24u) & 0xFFu);
        out.write(bytes, 4);
        return out;
    }

    std::istream& operator>>(std::istream& in, const read_le_int32& value) {
        char bytes[4];
        in.read(bytes, 4);
        if (!in) {
            return in;
        }

        std::uint32_t x = 0;
        x |= static_cast<std::uint32_t>(static_cast<unsigned char>(bytes[0]));
        x |= static_cast<std::uint32_t>(static_cast<unsigned char>(bytes[1])) << 8u;
        x |= static_cast<std::uint32_t>(static_cast<unsigned char>(bytes[2])) << 16u;
        x |= static_cast<std::uint32_t>(static_cast<unsigned char>(bytes[3])) << 24u;

        value.value() = static_cast<std::int32_t>(x);
        return in;
    }

    std::ostream& operator<<(std::ostream& out, const write_bool& value) {
        char byte = value.value() ? 1 : 0;
        out.write(&byte, 1);
        return out;
    }

    std::istream& operator>>(std::istream& in, const read_bool& value) {
        char byte = 0;
        in.read(&byte, 1);
        if (!in) {
            return in;
        }
        if (byte != 0 && byte != 1) {
            in.setstate(std::ios::failbit);
            return in;
        }
        value.value() = (byte == 1);
        return in;
    }

    std::ostream& operator<<(std::ostream& out, const write_c_str& value) {
        const char* s = value.value();
        if (s == nullptr) {
            char zero = '\0';
            out.write(&zero, 1);
            return out;
        }

        while (*s != '\0') {
            out.put(*s);
            ++s;
        }
        out.put('\0');
        return out;
    }

    std::istream& operator>>(std::istream& in, const read_c_str& value) {
        if (value.buffer() == nullptr || value.buffer_size() == 0) {
            in.setstate(std::ios::failbit);
            return in;
        }

        std::size_t pos = 0;
        while (true) {
            char ch = '\0';
            in.get(ch);
            if (!in) {
                return in;
            }

            if (pos >= value.buffer_size()) {
                in.setstate(std::ios::failbit);
                return in;
            }

            value.buffer()[pos++] = ch;

            if (ch == '\0') {
                return in;
            }
        }
    }
}