# Решение линейной системы Ax = b (C++)

Метод Гаусса с выбором главного элемента.

## Структура
```
src/
  main.cpp            — чтение системы, вызов решателя, вывод ответа
  matrix/             — libmatrix.a
    matrix.h  matrix.cpp  solver.cpp  main.cpp (тест библиотеки)
  vector/             — libvector.a
    vector.h  vector.cpp  main.cpp (тест библиотеки)
obj/                  — объектные файлы *.o
lib/                  — статические библиотеки *.a
Makefile, build.sh    — два способа сборки
input.txt             — пример системы 4x4
```

## Сборка и запуск
```bash
./build.sh            # или: make
./a.out               # встроенный пример 3x3, ответ x = (1, 2, 3)
./a.out input.txt     # система из файла
make test             # тесты библиотек: ./test_vector, ./test_matrix
```

Формат файла: `n`, затем n строк матрицы A, затем n чисел столбца b.
