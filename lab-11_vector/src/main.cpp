#include <iostream>
#include <cstring>
#include <cassert>

#include "my_vector.hpp"

namespace product {

    class Product {
    public:
        Product(const char* name, int quantity, double price)
            : name_(nullptr), quantity_(quantity), price_(price) {
            if (name == nullptr) {
                name_ = new char[1];
                name_[0] = '\0';
            } else {
                name_ = new char[std::strlen(name) + 1];
                std::strcpy(name_, name);
            }
        }

        Product(const Product& other)
            : name_(new char[std::strlen(other.name_) + 1]),
            quantity_(other.quantity_),
            price_(other.price_) {
            std::strcpy(name_, other.name_);
        }

        Product& operator=(const Product& other) {
            if (this != &other) {
                char* new_name = new char[std::strlen(other.name_) + 1];
                std::strcpy(new_name, other.name_);

                delete[] name_;
                name_ = new_name;
                quantity_ = other.quantity_;
                price_ = other.price_;
            }
            return *this;
        }

        ~Product() {
            delete[] name_;
        }

        friend std::ostream& operator<<(std::ostream& out, const Product& p);
        friend bool operator==(const Product& lhs, const Product& rhs);

    private:
        char* name_;
        int quantity_;
        double price_;
    };

    std::ostream& operator<<(std::ostream& out, const Product& p) {
        out << p.name_ << " " << p.quantity_ << " " << p.price_;
        return out;
    }

    bool operator==(const Product& lhs, const Product& rhs) {
        return std::strcmp(lhs.name_, rhs.name_) == 0
            && lhs.quantity_ == rhs.quantity_
            && lhs.price_ == rhs.price_;
    }

} // namespace product

namespace {

    template<class T>
    void test_my_vector(const T& first, const T& second) {
        {
            containers::my_vector<T> v;
            assert(v.size() == 0);
            assert(v.capacity() == 1);
            assert(v.empty());
        }

        {
            containers::my_vector<T> v;
            v.push_back(first);
            assert(v.size() == 1);
            assert(v.capacity() == 1);
            assert(!v.empty());
            assert(v[0] == first);

            v.push_back(second);
            assert(v.size() == 2);
            assert(v.capacity() == 2);
            assert(v[0] == first);
            assert(v[1] == second);

            v.pop_back();
            assert(v.size() == 1);
            assert(v[0] == first);

            v.clear();
            assert(v.size() == 0);
            assert(v.empty());
        }

        {
            containers::my_vector<T> v;
            v.push_back(first);
            v.push_back(second);

            containers::my_vector<T> copy(v);
            assert(copy.size() == 2);
            assert(copy.capacity() == v.capacity());
            assert(copy[0] == first);
            assert(copy[1] == second);
        }

        {
            containers::my_vector<T> v1;
            v1.push_back(first);
            v1.push_back(second);

            containers::my_vector<T> v2;
            v2.push_back(first);

            v2 = v1;
            assert(v2.size() == 2);
            assert(v2[0] == first);
            assert(v2[1] == second);
        }

        {
            containers::my_vector<T> v;
            v.reserve(5);
            assert(v.capacity() == 8);
            assert(v.size() == 0);

            v.push_back(first);
            assert(v[0] == first);
        }
    }

    template<class T>
    void test_my_vector_default_constructible() {
        {
            containers::my_vector<T> v(10);
            assert(v.size() == 10);
            assert(v.capacity() == 16);
            for (std::size_t i = 0; i < 10; ++i) {
                assert(v[i] == T());
            }
        }

        {
            containers::my_vector<T> v;
            v.resize(3);
            assert(v.size() == 3);
            assert(v.capacity() == 4);
            for (std::size_t i = 0; i < 3; ++i) {
                assert(v[i] == T());
            }

            v.resize(1);
            assert(v.size() == 1);
            assert(v[0] == T());
        }
    }
}

int main() {
    containers::my_vector<int> v;
    v.push_back(2);
    const int n{3};
    v.push_back(n);
    std::cout << v << std::endl;

    test_my_vector<int>(5, 10);
    test_my_vector<product::Product>(
        product::Product("asdf", 4, 12.0),
        product::Product("qwe", -1, 7.5)
    );
    test_my_vector_default_constructible<int>();

    return 0;
}