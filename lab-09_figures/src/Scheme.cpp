#include "Scheme.hpp"

Scheme::Scheme(int capacity) : figures_count_(0), capacity_(capacity), figures_(nullptr) {
    if (capacity_ < 0) {
        capacity_ = 0;
    }
    figures_ = new Figure*[capacity_];
    for (int i = 0; i < capacity_; ++i) {
        figures_[i] = nullptr;
    }
}

Scheme::~Scheme() {
    for (int i = 0; i < figures_count_; i++)
        delete figures_[i];
    delete [] figures_;
}

int Scheme::find_index_by_id(int id) const {
    for (int i = 0; i < figures_count_; ++i) {
        if (figures_[i]->get_id() == id) {
            return i;
        }
    }
    return -1;
}

void Scheme::push_back_figure(Figure *fg) {
    if (fg == nullptr) {
        return;
    }
    if (figures_count_ >= capacity_) {
        return;
    }
    if (find_index_by_id(fg->get_id()) != -1) {
        return;
    }
    figures_[figures_count_] = fg;
    ++figures_count_;
}

void Scheme::remove_figure(int id) {
    int index = find_index_by_id(id);
    if (index == -1) {
        return;
    }
    delete figures_[index];

    for (int i = index; i < figures_count_ - 1; ++i) {
        figures_[i] = figures_[i + 1];
    }

    --figures_count_;
    figures_[figures_count_] = nullptr;
}

void Scheme::print_all_figures() const {
    for (int i = 0; i < figures_count_; i++) {
        figures_[i]->print();
    }
}

void Scheme::zoom_figure(int id, int factor) {
    int index = find_index_by_id(id);
    if (index == -1) {
        return;
    }

    figures_[index]->zoom(factor);
}

Figure *Scheme::is_inside_figure(int x, int y) {
    for (int i = 0; i < figures_count_; i++) {
        if (figures_[i]->is_inside(x, y))
            return figures_[i];
    }
    return nullptr;
}

void Scheme::move(int id, int new_x, int new_y) {
    int index = find_index_by_id(id);
    if (index == -1) {
        return;
    }
    figures_[index]->move(new_x, new_y);
}