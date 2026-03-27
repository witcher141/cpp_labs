#ifndef MY_VECTOR_IMPL_H_
#define MY_VECTOR_IMPL_H_

#include <new>
#include <utility>

namespace containers {

    template<typename T>
    my_vector<T>::my_vector()
        : capacity_(1), size_(0),
        array_(reinterpret_cast<T*>(new char[sizeof(T) * capacity_])) {}

    template<typename T>
    my_vector<T>::my_vector(std::size_t n)
        : capacity_(1), size_(0), array_(nullptr) {
        reserve(n);
        size_ = n;
        for (std::size_t i = 0; i < size_; ++i) {
            new (array_ + i) T();
        }
    }

    template<typename T>
    my_vector<T>::my_vector(const my_vector& other)
        : capacity_(other.capacity_), size_(other.size_),
        array_(reinterpret_cast<T*>(new char[sizeof(T) * capacity_])) {
        for (std::size_t i = 0; i < size_; ++i) {
            new (array_ + i) T(other.array_[i]);
        }
    }

    template<typename T>
    my_vector<T>& my_vector<T>::operator=(const my_vector& other) {
        if (this != &other) {
            my_vector temp(other);
            std::swap(capacity_, temp.capacity_);
            std::swap(size_, temp.size_);
            std::swap(array_, temp.array_);
        }
        return *this;
    }

    template<typename T>
    void my_vector<T>::destroy_vector() {
        for (std::size_t i = 0; i < size_; ++i) {
            array_[i].~T();
        }
        delete[] reinterpret_cast<char*>(array_);
    }

    template<typename T>
    my_vector<T>::~my_vector() {
        destroy_vector();
    }

    template<typename T>
    std::size_t my_vector<T>::size() const {
        return size_;
    }

    template<typename T>
    std::size_t my_vector<T>::capacity() const {
        return capacity_;
    }

    template<typename T>
    bool my_vector<T>::empty() const {
        return size_ == 0;
    }

    template<typename T>
    std::size_t my_vector<T>::calc_capacity(std::size_t n) {
        std::size_t result = 1;
        while (result < n) {
            result *= 2;
        }
        return result;
    }

    template<typename T>
    void my_vector<T>::reserve(std::size_t n) {
        if (n <= capacity_) {
            return;
        }

        std::size_t new_capacity = calc_capacity(n);
        T* new_array = reinterpret_cast<T*>(new char[sizeof(T) * new_capacity]);

        for (std::size_t i = 0; i < size_; ++i) {
            new (new_array + i) T(array_[i]);
            array_[i].~T();
        }

        delete[] reinterpret_cast<char*>(array_);
        array_ = new_array;
        capacity_ = new_capacity;
    }

    template<typename T>
    void my_vector<T>::resize(std::size_t n) {
        if (n < size_) {
            while (size_ > n) {
                --size_;
                array_[size_].~T();
            }
        } else if (n > size_) {
            reserve(n);
            while (size_ < n) {
                new (array_ + size_) T();
                ++size_;
            }
        }
    }

    template<typename T>
    const T& my_vector<T>::operator[](std::size_t index) const {
        return array_[index];
    }

    template<typename T>
    T& my_vector<T>::operator[](std::size_t index) {
        return array_[index];
    }

    template<typename T>
    void my_vector<T>::push_back(const T& t) {
        reserve(size_ + 1);
        new (array_ + size_) T(t);
        ++size_;
    }

    template<typename T>
    void my_vector<T>::pop_back() {
        --size_;
        array_[size_].~T();
    }

    template<typename T>
    void my_vector<T>::clear() {
        for (std::size_t i = 0; i < size_; ++i) {
            array_[i].~T();
        }
        size_ = 0;
    }

    template<typename T>
    std::ostream& operator<<(std::ostream& out, const my_vector<T>& v) {
        for (std::size_t i = 0; i < v.size_; ++i) {
            if (i > 0) {
                out << " ";
            }
            out << v.array_[i];
        }
        return out;
    }
}

#endif // MY_VECTOR_IMPL_H_