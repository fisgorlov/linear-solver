# Makefile для решателя Ax = b
CXX      = g++
CXXFLAGS = -Wall -Wextra -O2
INC      = -I src/matrix -I src/vector

all: a.out test_vector test_matrix

# Объектные файлы
obj/vector.o: src/vector/vector.cpp src/vector/vector.h | obj
	$(CXX) $(CXXFLAGS) -c $< -I src/vector -o $@

obj/matrix.o: src/matrix/matrix.cpp src/matrix/matrix.h src/vector/vector.h | obj
	$(CXX) $(CXXFLAGS) -c $< $(INC) -o $@

obj/solver.o: src/matrix/solver.cpp src/matrix/matrix.h src/vector/vector.h | obj
	$(CXX) $(CXXFLAGS) -c $< $(INC) -o $@

# Статические библиотеки
lib/libvector.a: obj/vector.o | lib
	ar cr $@ $^

lib/libmatrix.a: obj/matrix.o obj/solver.o | lib
	ar cr $@ $^

# Итоговая программа
a.out: src/main.cpp lib/libmatrix.a lib/libvector.a
	$(CXX) $(CXXFLAGS) $< $(INC) -L lib -lmatrix -lvector -o $@

# Тесты библиотек
test_vector: src/vector/main.cpp lib/libvector.a
	$(CXX) $(CXXFLAGS) $< -I src/vector -L lib -lvector -o $@

test_matrix: src/matrix/main.cpp lib/libmatrix.a lib/libvector.a
	$(CXX) $(CXXFLAGS) $< $(INC) -L lib -lmatrix -lvector -o $@

obj lib:
	mkdir -p $@

run: a.out
	./a.out

test: test_vector test_matrix
	./test_vector
	./test_matrix

clean:
	rm -f obj/*.o lib/*.a a.out test_vector test_matrix

.PHONY: all run test clean
