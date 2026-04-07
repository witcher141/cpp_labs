#ifndef MY_ARRAY_H_
#define MY_ARRAY_H_

#include <cstddef>
#include <cstdint>
#include <stdexcept>

namespace lab_13 {

template<typename T, std::size_t N>
class my_array {
    static_assert(N > 0, "N must be greater than 0");
private:
    T data_[N];

public:
    T& at(std::size_t index) {
        if (index >= N) {
            throw std::out_of_range("index out of range");
        }
        return data_[index];
    }

    const T& at(std::size_t index) const {
        if (index >= N) {
            throw std::out_of_range("index out of range");
        }
        return data_[index];
    }

    T& operator[](std::size_t index){
        return data_[index];
    }

    const T& operator[](std::size_t index) const {
        return data_[index];
    }

    static constexpr bool empty() noexcept {
        return false;
    }
    
    static constexpr std::size_t size() noexcept {
        return N;
    }

    void fill(const T& val) {
        for (std::size_t i = 0; i < N; ++i) {
            data_[i] = val;
        }
    }
};

template<std::size_t N>
class my_array<bool, N> {
    static_assert(N > 0, "N must be greater than 0");

private:
    static const std::size_t kBytes = (N + 7) / 8;
    std::uint8_t data_[kBytes]{};

    class reference {
    private:
        std::uint8_t& byte_;
        std::uint8_t mask_;

    public:
        reference(std::uint8_t& byte, std::size_t bit)
            : byte_(byte), mask_(static_cast<std::uint8_t>(1u << bit)) {
        }

        reference& operator=(bool value) {
            if (value) {
                byte_ |= mask_;
            } else {
                byte_ &= static_cast<std::uint8_t>(~mask_);
            }
            return *this;
        }

        reference& operator=(const reference& other) {
            return *this = static_cast<bool>(other);
        }

        operator bool() const {
            return (byte_ & mask_) != 0;
        }
    };

public:
    bool at(std::size_t index) const {
        if (index >= N) {
            throw std::out_of_range("index out of range");
        }
        return (*this)[index];
    }

    reference at(std::size_t index) {
        if (index >= N) {
            throw std::out_of_range("index out of range");
        }
        return (*this)[index];
    }

    bool operator[](std::size_t index) const {
        return ((data_[index / 8] >> (index % 8)) & 1u) != 0;
    }

    reference operator[](std::size_t index) {
        return reference(data_[index / 8], index % 8);
    }

    static constexpr bool empty() noexcept {
        return false;
    }

    static constexpr std::size_t size() noexcept {
        return N;
    }

    void fill(bool val) noexcept {
        const std::uint8_t byte = val ? static_cast<std::uint8_t>(0xFFu)
                                        : static_cast<std::uint8_t>(0u);
        for (std::size_t i = 0; i < kBytes; ++i) {
            data_[i] = byte;
        }
    }
};

}  // namespace lab_13

#endif  // MY_ARRAY_H_
