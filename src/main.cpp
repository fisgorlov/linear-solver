#include <fstream>
#include <iostream>

#include "matrix.h"
#include "vector.h"

// Формат входного файла:
//   n
//   a11 a12 ... a1n
//   ...
//   an1 an2 ... ann
//   b1 b2 ... bn
static bool read_system(std::istream& in, Matrix& A, Vector& b) {
    std::size_t n;
    if (!(in >> n) || n == 0) return false;
    A = Matrix(n, n);
    b = Vector(n);
    for (std::size_t i = 0; i < n; ++i)
        for (std::size_t j = 0; j < n; ++j)
            if (!(in >> A(i, j))) return false;
    for (std::size_t i = 0; i < n; ++i)
        if (!(in >> b[i])) return false;
    return true;
}

int main(int argc, char* argv[]) {
    Matrix A;
    Vector b;

    if (argc > 1) {
        std::ifstream file(argv[1]);
        if (!file || !read_system(file, A, b)) {
            std::cerr << "Не удалось прочитать систему из " << argv[1] << '\n';
            return 1;
        }
    } else {
        // Пример по умолчанию, точное решение x = (1, 2, 3)
        A = Matrix(3, 3);
        double a[3][3] = {{2, 1, -1}, {-3, -1, 2}, {-2, 1, 2}};
        for (int i = 0; i < 3; ++i)
            for (int j = 0; j < 3; ++j) A(i, j) = a[i][j];
        b = Vector(3);
        b[0] = 1; b[1] = 1; b[2] = 6;
    }

    std::cout << "Матрица A:\n";
    A.print();
    std::cout << "Столбец b:\n";
    b.print();

    try {
        Vector x = solve(A, b);
        std::cout << "Решение x:\n";
        x.print();
        std::cout << "Невязка ||Ax - b|| = " << (A * x - b).norm() << '\n';
    } catch (const std::exception& e) {
        std::cerr << "Ошибка: " << e.what() << '\n';
        return 1;
    }
    return 0;
}
