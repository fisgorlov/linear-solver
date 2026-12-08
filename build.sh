#!/bin/bash
# Сборка проекта вручную, теми же командами, что на доске.
set -e
cd "$(dirname "$0")"
mkdir -p obj lib

# 1) Компилируем каждый .cpp библиотек в объектный файл (.o)
g++ -c src/vector/vector.cpp -o obj/vector.o
g++ -c src/matrix/matrix.cpp -I src/vector -o obj/matrix.o
g++ -c src/matrix/solver.cpp -I src/vector -o obj/solver.o

# 2) Собираем статические библиотеки (.a) из объектных файлов
ar cr lib/libvector.a obj/vector.o
ar cr lib/libmatrix.a obj/matrix.o obj/solver.o

# 3) Компилируем main.cpp и линкуем с библиотеками
#    -I  где искать заголовки, -L  где искать библиотеки, -l  какие библиотеки брать
#    main.cpp стоит ДО -l: компоновщик берёт из .a только то, что уже кому-то нужно
g++ -o a.out src/main.cpp -I src/matrix -I src/vector -L lib -lmatrix -lvector

# 4) Тестовые программы каждой библиотеки (src/vector/main.cpp, src/matrix/main.cpp)
g++ -o test_vector src/vector/main.cpp -I src/vector -L lib -lvector
g++ -o test_matrix src/matrix/main.cpp -I src/matrix -I src/vector -L lib -lmatrix -lvector

echo "Готово: ./a.out  (тесты: ./test_vector, ./test_matrix)"
