#ifndef LAB_12_EXCEPTIONS_MATRIX_H
#define LAB_12_EXCEPTIONS_MATRIX_H

#include <cstddef>
#include <iosfwd>
#include <stdexcept>
#include <string>
#include <vector>

namespace my_matrix
{

    class MatrixException : public std::runtime_error
    {
    public:
        explicit MatrixException(const std::string &message);
    };

    class Matrix
    {
    public:
        Matrix() = default;
        Matrix(std::size_t rows, std::size_t cols);

        std::size_t rows() const noexcept;
        std::size_t cols() const noexcept;

        int elem(long long row, long long col) const;

        void print(std::ostream &out) const;

        Matrix operator+(const Matrix &other) const;
        Matrix operator*(const Matrix &other) const;

        static Matrix load_from_file(const std::string &filename);

        friend std::ostream &operator<<(std::ostream &out, const Matrix &matrix);

    private:
        std::size_t rows_ = 0;
        std::size_t cols_ = 0;
        std::vector<int> data_;

        std::size_t index(std::size_t row, std::size_t col) const noexcept;
        static std::size_t checked_size(std::size_t rows, std::size_t cols);
    };

}

#endif // LAB_12_EXCEPTIONS_MATRIX_H