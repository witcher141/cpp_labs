#include "my_vector.hpp"

MyVector::MyVector() {
    _data = new int[2];
    _capacity = 2;
    _size = 0;
}

MyVector::MyVector(const MyVector &vector) {
    _size = vector._size;
    _capacity = vector._capacity;
    _data = new int[_capacity];
    for (std::size_t i = 0; i < _size; i++)
        _data[i] = vector._data[i];
}

MyVector& MyVector::operator=(const MyVector& other) {

    if (this == &other)
        return *this;

    int* new_data = new int[other._capacity];
    for (std::size_t i = 0; i < other._size; ++i)
        new_data[i] = other._data[i];

    delete[] _data;
    _data = new_data;
    _size = other._size;
    _capacity = other._capacity;

    return *this;
}

MyVector::MyVector(std::size_t init_capacity) {
    _data = new int[init_capacity];
    _capacity = init_capacity;
    _size = 0;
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

    int *t = new int[new_capacity];

    for (size_t i = 0; i < _size; i++)
        t[i] = _data[i];

    delete[] _data;
    _data = t;
    _capacity = new_capacity;
}

void MyVector::resize(std::size_t new_size) {

    if (new_size <= _capacity) {
        if (new_size > _size) {
            for (std::size_t i = _size; i < new_size; ++i)
                _data[i] = 0;
        }
        _size = new_size;
        return;
    }

    std::size_t new_capacity = (_capacity * 2 > new_size) ? _capacity * 2 : new_size;

    int *t = new int[new_capacity];
    for (std::size_t i = 0; i < _size; ++i)
        t[i] = _data[i];
    for (std::size_t i = _size; i < new_size; ++i)
        t[i] = 0;

    delete[] _data;
    _data = t;
    _capacity = new_capacity;
    _size = new_size;
}

void MyVector::push_back(int value) {
    if (_size == _capacity) {
        int *t = new int[_capacity * 2];

        for (size_t i = 0; i < _size; i++)
            t[i] = _data[i];

        delete[] _data;
        _data = t;
        _capacity *= 2;
    }

    _data[_size] = value;
    _size++;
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