// ННГУ, ИИТММ, Курс "Алгоритмы и структуры данных"
//
// Copyright (c) Сысоев А.В.
//
// Тестирование матриц

#include <iostream>
#include "tmatrix.h"

int main()
{
  int size;
  std::cout << "Введите размер квадратных матриц: ";
  if (!(std::cin >> size) || size < 1 || size > MAX_MATRIX_SIZE)
  {
    std::cerr << "Недопустимый размер матрицы\n";
    return 1;
  }

  TDynamicMatrix<double> a(size), b(size);
  std::cout << "Введите элементы матрицы A по строкам:\n";
  if (!(std::cin >> a))
  {
    std::cerr << "Ошибка ввода матрицы A\n";
    return 1;
  }
  std::cout << "Введите элементы матрицы B по строкам:\n";
  if (!(std::cin >> b))
  {
    std::cerr << "Ошибка ввода матрицы B\n";
    return 1;
  }

  TDynamicMatrix<double> copy = a;
  std::cout << "Копия A:\n" << copy;
  std::cout << "A и B " << (a == b ? "равны\n" : "различаются\n");
  std::cout << "A + B:\n" << a + b;
  std::cout << "A - B:\n" << a - b;
  std::cout << "A * B:\n" << a * b;
}
