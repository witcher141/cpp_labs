#ifndef MY_VECTOR_H_
#define MY_VECTOR_H_

#include <cstddef>
#include <iostream>

namespace containers {

    template<typename T>
    class my_vector {
    public:
        my_vector();
        explicit my_vector(std::size_t n);
        my_vector(const my_vector& other);
        my_vector& operator=(const my_vector& other);
        ~my_vector();

        std::size_t size() const;
        std::size_t capacity() const;
        bool empty() const;

        void resize(std::size_t n);
        void reserve(std::size_t n);

        const T& operator[](std::size_t index) const;
        T& operator[](std::size_t index);

        void push_back(const T& t);
        void pop_back();
        void clear();

        template<typename U>
        friend std::ostream& operator<<(std::ostream& out, const my_vector<U>& v);

    private:
        void destroy_vector();
        static std::size_t calc_capacity(std::size_t n);

        std::size_t capacity_;
        std::size_t size_;
        T* array_;
    };
}

#include "my_vector_impl.hpp"

#endif // MY_VECTOR_H_