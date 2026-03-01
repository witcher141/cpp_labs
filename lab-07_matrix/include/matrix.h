#ifndef LAB_08_MATRIX_H
#define LAB_08_MATRIX_H

#include <cstdio>
#include <cstddef>
#include <stdexcept>

class Matrix {
private:
  void DeleteMatrix();

public:
  Matrix(size_t r, size_t c);
  Matrix(const Matrix& matrix);
  Matrix& operator=(const Matrix& matrix);
  ~Matrix();

  size_t get_rows() const;
  size_t get_cols() const;

  void set(size_t i, size_t j, int val);
  int get(size_t i, size_t j) const;
  void print(FILE *f) const;

  Matrix operator+(const Matrix& m) const;
  Matrix operator-(const Matrix& m) const;
  Matrix operator*(const Matrix& m) const;

  Matrix& operator+=(const Matrix& m);
  Matrix& operator-=(const Matrix& m);
  Matrix& operator*=(const Matrix& m);

  bool operator==(const Matrix& m) const;
  bool operator!=(const Matrix& m) const;

private:
  size_t _rows;
  size_t _cols;
  int **_data;
};

#endif
