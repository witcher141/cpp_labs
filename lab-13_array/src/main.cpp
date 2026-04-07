#include <cassert>
#include <stdexcept>
#include "my_array.h"

using lab_13::my_array;

int main() {
    {
        my_array<int, 5> a;

        static_assert(sizeof(my_array<int, 5>) == sizeof(int[5]),"must have the same size");

        assert(!a.empty());
        assert(a.size() == 5);

        a.fill(7);
        for (std::size_t i = 0; i < a.size(); ++i) {
            assert(a[i] == 7);
        }

        a[2] = 10;
        assert(a[2] == 10);
        assert(a.at(2) == 10);

        bool thrown = false;
        try {
            (void)a.at(5);
        } catch (const std::out_of_range&) {
            thrown = true;
        }
        assert(thrown);
    }

    {
        my_array<bool, 10> b;

        static_assert(sizeof(my_array<bool, 10>) == 2,"must take ceil(N / 8) bytes");

        assert(!b.empty());
        assert(b.size() == 10);

        b.fill(false);
        for (std::size_t i = 0; i < b.size(); ++i) {
            assert(static_cast<bool>(b[i]) == false);
        }

        b[0] = true;
        b[3] = true;
        b[9] = true;

        assert(static_cast<bool>(b[0]) == true);
        assert(static_cast<bool>(b[1]) == false);
        assert(static_cast<bool>(b[3]) == true);
        assert(static_cast<bool>(b.at(9)) == true);

        b[1] = b[0];
        assert(static_cast<bool>(b[1]) == true);

        bool thrown = false;
        try {
            (void)b.at(10);
        } catch (const std::out_of_range&) {
            thrown = true;
        }
        assert(thrown);
    }

    return 0;
}