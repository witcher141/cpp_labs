#include <fstream>
#include <iostream>
#include <limits>
#include "matrix.h"

namespace my_matrix {

MatrixException::MatrixException(const std::string& message)
    : std::runtime_error(message) {
}

std::size_t Matrix::checked_size(std::size_t rows, std::size_t cols) {
    if (cols != 0 && rows > std::numeric_limits<std::size_t>::max() / cols) {
        throw std::bad_alloc();
    }
    return rows * cols;
}

Matrix::Matrix(std::size_t rows, std::size_t cols)
    : rows_(rows), cols_(cols) {
    const std::size_t total = checked_size(rows, cols);
    try {
        data_.assign(total, 0);
    } catch (const std::length_error&) {
        throw std::bad_alloc();
    }
}

std::size_t Matrix::rows() const noexcept {
    return rows_;
}

std::size_t Matrix::cols() const noexcept {
    return cols_;
}

std::size_t Matrix::index(std::size_t row, std::size_t col) const noexcept {
    return row * cols_ + col;
}

int Matrix::elem(long long row, long long col) const {
    if (row < 0 || col < 0) {
        throw MatrixException("ACCESS: bad index.");
    }

    const std::size_t row_index = static_cast<std::size_t>(row);
    const std::size_t col_index = static_cast<std::size_t>(col);

    if (row_index >= rows_ || col_index >= cols_) {
        throw MatrixException("ACCESS: bad index.");
    }

    return data_[index(row_index, col_index)];
}

void Matrix::print(std::ostream& out) const {
    for (std::size_t i = 0; i < rows_; ++i) {
        for (std::size_t j = 0; j < cols_; ++j) {
            if (j != 0) {
                out << ' ';
            }
            out << data_[index(i, j)];
        }
        out << '\n';
    }
}

Matrix Matrix::operator+(const Matrix& other) const {
    if (rows_ != other.rows_ || cols_ != other.cols_) {
        throw MatrixException("ADD: dimensions do not match.");
    }

    Matrix result(rows_, cols_);
    for (std::size_t i = 0; i < data_.size(); ++i) {
        result.data_[i] = data_[i] + other.data_[i];
    }
    return result;
}

Matrix Matrix::operator*(const Matrix& other) const {
    if (cols_ != other.rows_) {
        throw MatrixException("MUL: #arg1.columns != #arg2.rows.");
    }

    Matrix result(rows_, other.cols_);

    for (std::size_t i = 0; i < rows_; ++i) {
        for (std::size_t j = 0; j < other.cols_; ++j) {
            int sum = 0;
            for (std::size_t k = 0; k < cols_; ++k) {
                sum += data_[index(i, k)] * other.data_[other.index(k, j)];
            }
            result.data_[result.index(i, j)] = sum;
        }
    }

    return result;
}

Matrix Matrix::load_from_file(const std::string& filename) {
    std::ifstream input(filename);
    if (!input.is_open()) {
        throw MatrixException("LOAD: unable to open file.");
    }

    long long rows_input = 0;
    long long cols_input = 0;

    if (!(input >> rows_input >> cols_input)) {
        throw MatrixException("LOAD: invalid file format.");
    }

    if (rows_input <= 0 || cols_input <= 0 ||
        rows_input > 1000000 || cols_input > 1000000) {
        throw MatrixException("LOAD: invalid file format.");
    }

    Matrix result(static_cast<std::size_t>(rows_input),
                  static_cast<std::size_t>(cols_input));

    for (std::size_t i = 0; i < result.rows_; ++i) {
        for (std::size_t j = 0; j < result.cols_; ++j) {
            int value = 0;
            if (!(input >> value)) {
                throw MatrixException("LOAD: invalid file format.");
            }
            result.data_[result.index(i, j)] = value;
        }
    }

    return result;
}

std::ostream& operator<<(std::ostream& out, const Matrix& matrix) {
    matrix.print(out);
    return out;
}

}