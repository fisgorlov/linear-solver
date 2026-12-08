#include "matrix.h"

#include <iomanip>
#include <stdexcept>

Matrix::Matrix(std::size_t rows, std::size_t cols)
    : rows_(rows), cols_(cols), data_(rows * cols, 0.0) {}

std::size_t Matrix::rows() const { return rows_; }
std::size_t Matrix::cols() const { return cols_; }

double& Matrix::operator()(std::size_t i, std::size_t j) {
    return data_.at(i * cols_ + j);
}
const double& Matrix::operator()(std::size_t i, std::size_t j) const {
    return data_.at(i * cols_ + j);
}

Vector Matrix::operator*(const Vector& v) const {
    if (cols_ != v.size())
        throw std::invalid_argument("Matrix * Vector: размеры не совпадают");
    Vector r(rows_);
    for (std::size_t i = 0; i < rows_; ++i) {
        double s = 0.0;
        for (std::size_t j = 0; j < cols_; ++j)
            s += (*this)(i, j) * v[j];
        r[i] = s;
    }
    return r;
}

void Matrix::print(std::ostream& out) const {
    for (std::size_t i = 0; i < rows_; ++i) {
        for (std::size_t j = 0; j < cols_; ++j)
            out << std::setw(12) << std::setprecision(6) << (*this)(i, j);
        out << '\n';
    }
}
