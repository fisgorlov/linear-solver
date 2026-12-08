#include "vector.h"

#include <cmath>
#include <iomanip>
#include <stdexcept>

Vector::Vector(std::size_t n) : data_(n, 0.0) {}

std::size_t Vector::size() const { return data_.size(); }

double& Vector::operator[](std::size_t i) { return data_.at(i); }
const double& Vector::operator[](std::size_t i) const { return data_.at(i); }

Vector Vector::operator-(const Vector& other) const {
    if (size() != other.size())
        throw std::invalid_argument("Vector: разные размеры");
    Vector r(size());
    for (std::size_t i = 0; i < size(); ++i)
        r[i] = data_[i] - other[i];
    return r;
}

double Vector::norm() const {
    double s = 0.0;
    for (double v : data_) s += v * v;
    return std::sqrt(s);
}

void Vector::print(std::ostream& out) const {
    for (std::size_t i = 0; i < size(); ++i)
        out << std::setw(12) << std::setprecision(6) << data_[i] << '\n';
}
