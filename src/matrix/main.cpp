// Отдельная проверка библиотеки libmatrix.a: умножение и решатель
#include <iostream>

#include "matrix.h"

int main() {
    // A = [[3, 2], [1, 2]], x = (1, 1)  =>  b = A*x = (5, 3)
    Matrix A(2, 2);
    A(0, 0) = 3; A(0, 1) = 2;
    A(1, 0) = 1; A(1, 1) = 2;

    Vector x0(2);
    x0[0] = 1; x0[1] = 1;

    Vector b = A * x0;
    std::cout << "A * (1, 1) =\n";
    b.print();

    Vector x = solve(A, b);
    std::cout << "solve(A, b) =\n";
    x.print();
    std::cout << "||x - (1,1)|| = " << (x - x0).norm() << '\n';
    return 0;
}
