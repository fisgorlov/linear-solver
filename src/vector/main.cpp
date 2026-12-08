// Отдельная проверка библиотеки libvector.a (без матриц)
#include <iostream>

#include "vector.h"

int main() {
    Vector a(3), b(3);
    for (std::size_t i = 0; i < 3; ++i) {
        a[i] = i + 1;   // (1, 2, 3)
        b[i] = 1;       // (1, 1, 1)
    }
    Vector d = a - b;   // (0, 1, 2)
    std::cout << "a - b =\n";
    d.print();
    std::cout << "||a - b|| = " << d.norm() << "  (ожидается sqrt(5) = 2.23607)\n";
    return 0;
}
