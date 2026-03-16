#include "my_vector.hpp"

#include <algorithm>

MyVector::MyVector() : MyVector(2) {
}

MyVector::MyVector(std::size_t init_capacity)
    : _size(0), _capacity(init_capacity), _data(new int[init_capacity]) {
}

MyVector::MyVector(const MyVector& other)
    : _size(other._size), _capacity(other._capacity), _data(new int[other._capacity]) {
    std::copy(other._data, other._data + _size, _data);
}

MyVector& MyVector::operator=(const MyVector& other) {

    if (this == &other)
        return *this;

    int* new_data = new int[other._capacity];
    std::copy(other._data, other._data + other._size, new_data);

    delete[] _data;
    _data = new_data;
    _size = other._size;
    _capacity = other._capacity;

    return *this;
}

MyVector::~MyVector() {
    delete[] _data;
}

void MyVector::set(std::size_t index, int value) {
    if (index >= _size)
        throw std::out_of_range("Invalid index");

    _data[index] = value;
}

int MyVector::get(std::size_t index) const {
    if (index >= _size)
        throw std::out_of_range("Invalid index");

    return _data[index];
}

std::size_t MyVector::size() const {
    return _size;
}

std::size_t MyVector::capacity() const {
    return _capacity;
}

void MyVector::reserve(std::size_t new_capacity) {

    if (new_capacity <= _capacity)
        return;

    int* new_data = new int[new_capacity];
    std::copy(_data, _data + _size, new_data);

    delete[] _data;
    _data = new_data;;
    _capacity = new_capacity;
}

void MyVector::resize(std::size_t new_size) {

    if (new_size > _capacity) {
        std::size_t new_capacity = std::max(new_size, _capacity * 2);
        reserve(new_capacity);
    }

    if (new_size > _size) {
        std::fill(_data + _size, _data + new_size, 0);
    }

    _size = new_size;
}

void MyVector::push_back(int value) {
    if (_size == _capacity) {
        reserve(_capacity == 0 ? 1 : _capacity * 2);
    }

    _data[_size] = value;
    ++_size;
}

void MyVector::insert(std::size_t index, int value) {

    if (index > _size)
        throw std::runtime_error("Invalid index");

    if (_size == _capacity)
        reserve(_capacity * 2);

    for (std::size_t i = _size; i > index; i--)
        _data[i] = _data[i - 1];

    _size++;
    _data[index] = value;
}

void MyVector::erase(std::size_t index) {

    if (index >= _size)
        throw std::runtime_error("Invalid index");

    for (std::size_t i = index; i < _size - 1; i++) {
        _data[i] = _data[i + 1];
    }

    _size--;
}