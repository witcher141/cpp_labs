#ifndef LAB10_MANIP_H_INCLUDED
#define LAB10_MANIP_H_INCLUDED

#include <cstddef>
#include <cstdint>
#include <iosfwd>

namespace employee {

    class write_le_int32 {
    public:
        explicit write_le_int32(std::int32_t value);
        std::int32_t value() const;

    private:
        std::int32_t value_;
    };

    class read_le_int32 {
    public:
        explicit read_le_int32(std::int32_t& value);
        std::int32_t& value() const;

    private:
        std::int32_t& value_;
    };

    class write_bool {
    public:
        explicit write_bool(bool value);
        bool value() const;

    private:
        bool value_;
    };

    class read_bool {
    public:
        explicit read_bool(bool& value);
        bool& value() const;

    private:
        bool& value_;
    };

    class write_c_str {
    public:
        explicit write_c_str(const char* str);
        const char* value() const;

    private:
        const char* str_;
    };

    class read_c_str {
    public:
        read_c_str(char* buffer, std::size_t buffer_size);
        char* buffer() const;
        std::size_t buffer_size() const;

    private:
        char* buffer_;
        std::size_t buffer_size_;
    };

    std::ostream& operator<<(std::ostream& out, const write_le_int32& value);
    std::istream& operator>>(std::istream& in, const read_le_int32& value);

    std::ostream& operator<<(std::ostream& out, const write_bool& value);
    std::istream& operator>>(std::istream& in, const read_bool& value);

    std::ostream& operator<<(std::ostream& out, const write_c_str& value);
    std::istream& operator>>(std::istream& in, const read_c_str& value);
}

#endif