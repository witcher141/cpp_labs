#include <cstring>
#include <cstdio>
#include <stdexcept>
#include "Circle.hpp"

Circle::Circle(int id, int x, int y, int radius, const char* label)
    : Figure(id, x, y), radius_(radius), label_(nullptr) {
    if (radius_ < 0) {
        radius_ = 0;
    }
    if (label == nullptr) {
        label_ = new char[1];
        label_[0] = '\0';
        return;
    }
    size_t len = std::strlen(label);
    label_ = new char[len + 1];
    std::strcpy(label_, label);
}

Circle::~Circle() {
    delete[] label_;
}

void Circle::print() const {
    printf("Circle %d: x = %d y = %d radius = %d label = %s\n", id, x, y, radius_, label_);
}

bool Circle::is_inside(int x, int y) const {
    return (this->x - x) * (this->x - x) + (this->y - y) * (this->y - y) <= radius_ * radius_;
}

void Circle::zoom(int factor) {
    if (factor <= 0)
        return;
    radius_ *= factor;
}