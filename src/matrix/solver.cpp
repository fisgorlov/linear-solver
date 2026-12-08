#include "matrix.h"

#include <cmath>
#include <stdexcept>
#include <utility>

// Метод Гаусса с частичным выбором главного элемента.
// A и b передаются по значению: внутри мы их портим, а у вызывающего они остаются целыми.
Vector solve(Matrix A, Vector b) {
    const std::size_t n = A.rows();
    if (A.cols() != n || b.size() != n)
        throw std::invalid_argument("solve: нужна квадратная A и b той же размерности");

    const double eps = 1e-12;

    // Прямой ход: приводим A к верхнетреугольному виду
    for (std::size_t k = 0; k < n; ++k) {
        // ищем строку с максимальным по модулю элементом в столбце k
        std::size_t p = k;
        for (std::size_t i = k + 1; i < n; ++i)
            if (std::fabs(A(i, k)) > std::fabs(A(p, k))) p = i;

        if (std::fabs(A(p, k)) < eps)
            throw std::runtime_error("solve: матрица вырождена");

        // меняем строки k и p местами
        if (p != k) {
            for (std::size_t j = 0; j < n; ++j) std::swap(A(k, j), A(p, j));
            std::swap(b[k], b[p]);
        }

        // зануляем элементы под диагональю
        for (std::size_t i = k + 1; i < n; ++i) {
            double f = A(i, k) / A(k, k);
            for (std::size_t j = k; j < n; ++j) A(i, j) -= f * A(k, j);
            b[i] -= f * b[k];
        }
    }

    // Обратный ход: находим x снизу вверх
    Vector x(n);
    for (std::size_t i = n; i-- > 0;) {
        double s = b[i];
        for (std::size_t j = i + 1; j < n; ++j) s -= A(i, j) * x[j];
        x[i] = s / A(i, i);
    }
    return x;
}
