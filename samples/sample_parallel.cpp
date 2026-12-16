#include <chrono>
#include <cstdlib>
#include <iostream>
#include <thread>
#include "tmatrix.h"

int main(int argc, char* argv[])
{
  size_t n = 1000;       // размер матрицы
  const int repeats = 10; // сколько раз повторить умножение на всех ядрах
  if (argc > 1)
    n = std::strtoul(argv[1], nullptr, 10);

  size_t cores = std::thread::hardware_concurrency();
  std::cout << "Размер матрицы: " << n << " x " << n << std::endl;
  std::cout << "Ядер (потоков) в системе: " << cores << std::endl;

  TDynamicMatrix<double> a(n), b(n);
  for (size_t i = 0; i < n; i++)
    for (size_t j = 0; j < n; j++)
    {
      a[i][j] = (i + j) % 7 * 0.5;
      b[i][j] = (i * 3 + j) % 5 * 0.25;
    }

  typedef std::chrono::steady_clock Clock;

  std::cout << "\nЭтап 1: один поток (загружено одно ядро)" << std::endl;
  Clock::time_point t0 = Clock::now();
  TDynamicMatrix<double> single = a.multiply(b, 1);
  double msSingle = std::chrono::duration<double, std::milli>(Clock::now() - t0).count();
  std::cout << "  время: " << msSingle << " мс" << std::endl;

  std::cout << "\nЭтап 2: все ядра, " << repeats << " раз подряд" << std::endl;
  double msTotal = 0;
  TDynamicMatrix<double> parallel(1);
  for (int r = 1; r <= repeats; r++)
  {
    t0 = Clock::now();
    parallel = a.multiply(b, cores);
    double ms = std::chrono::duration<double, std::milli>(Clock::now() - t0).count();
    msTotal += ms;
    std::cout << "  запуск " << r << ": " << ms << " мс" << std::endl;
  }

  double msAvg = msTotal / repeats;
  std::cout << "\nСреднее время на всех ядрах: " << msAvg << " мс" << std::endl;
  std::cout << "Ускорение: в " << msSingle / msAvg << " раз" << std::endl;
  std::cout << "Результаты совпадают: " << (single == parallel ? "да" : "НЕТ") << std::endl;
  return 0;
}