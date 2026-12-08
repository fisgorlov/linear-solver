#ifndef MATRIX_H
#define MATRIX_H

#include <cstddef>
#include <iostream>
#include <vector>

#include "vector.h"

// Квадратная (или прямоугольная) матрица, хранится построчно
class Matrix {
public:
    Matrix(std::size_t rows = 0, std::size_t cols = 0);

    std::size_t rows() const;
    std::size_t cols() const;

    double& operator()(std::size_t i, std::size_t j);
    const double& operator()(std::size_t i, std::size_t j) const;

    Vector operator*(const Vector& v) const;  // A * x

    void print(std::ostream& out = std::cout) const;

private:
    std::size_t rows_, cols_;
    std::vector<double> data_;
};

// Решение Ax = b методом Гаусса с выбором главного элемента (solver.cpp)
Vector solve(Matrix A, Vector b);

#endif // MATRIX_H
