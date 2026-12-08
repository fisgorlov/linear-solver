#ifndef VECTOR_H
#define VECTOR_H

#include <cstddef>
#include <iostream>
#include <vector>

// Столбец чисел (x или b в системе Ax = b)
class Vector {
public:
    explicit Vector(std::size_t n = 0);

    std::size_t size() const;

    double& operator[](std::size_t i);
    const double& operator[](std::size_t i) const;

    Vector operator-(const Vector& other) const;  // разность векторов
    double norm() const;                          // евклидова норма

    void print(std::ostream& out = std::cout) const;

private:
    std::vector<double> data_;
};

#endif // VECTOR_H
