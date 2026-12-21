// ННГУ, ИИТММ, Курс "Алгоритмы и структуры данных"
//
// Copyright (c) Сысоев А.В.
//
// Тестирование матриц

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

#include <cstddef>
#include <iostream>
#include <limits>
#include <stdexcept>

#include "tmatrix.h"

using namespace std;

using Matrix = TDynamicMatrix<int>;
using Vector = TDynamicVector<int>;

const size_t MAX_INTERACTIVE_SIZE = 100;

#ifdef _WIN32
// Короче сетлокал нифига не сработал, я нашел как временно переключить консоль на UTF-8 и возвращает прежние кодовые страницы при выходе
class ConsoleUtf8Guard
{
  UINT oldOutputCP;
  UINT oldInputCP;
public:
  ConsoleUtf8Guard()
    : oldOutputCP(GetConsoleOutputCP()), oldInputCP(GetConsoleCP())
  {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
  }
  ~ConsoleUtf8Guard()
  {
    if (oldOutputCP != 0)
      SetConsoleOutputCP(oldOutputCP);
    if (oldInputCP != 0)
      SetConsoleCP(oldInputCP);
  }
  ConsoleUtf8Guard(const ConsoleUtf8Guard&) = delete;
  ConsoleUtf8Guard& operator=(const ConsoleUtf8Guard&) = delete;
};
#endif

// Переводит поток в норм сост после неверного ввода
void ignoreLine()
{
  cin.clear();
  cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

// Читает одно целое число; при ошибке сообщает о ней и очищает поток
bool readInt(int& value)
{
  if (cin >> value)
    return true;
  if (!cin.eof())
  {
    ignoreLine();
    cout << "Ошибка: ожидалось целое число." << endl;
  }
  return false;
}

size_t readSize()
{
  while (true)
  {
    cout << "Введите размер квадратных матриц n (от 1 до "
      << MAX_INTERACTIVE_SIZE << "): ";
    int value = 0;
    if (!readInt(value))
    {
      if (cin.eof())
      {
        cout << "\nВвод завершён." << endl;
        return 0;
      }
      continue;
    }
    if (value >= 1 && static_cast<size_t>(value) <= MAX_INTERACTIVE_SIZE)
      return static_cast<size_t>(value);
    cout << "Размер должен быть от 1 до " << MAX_INTERACTIVE_SIZE << "." << endl;
  }
}

bool readMatrix(const char* name, Matrix& m)
{
  cout << "Введите элементы матрицы " << name << " ("
    << m.size() << "x" << m.size() << ") построчно:" << endl;
  for (size_t i = 0; i < m.size(); i++)
    for (size_t j = 0; j < m.size(); j++)
      if (!readInt(m[i][j]))
      {
        cout << "Ввод матрицы " << name << " прерван." << endl;
        return false;
      }
  return true;
}

bool readVector(Vector& v)
{
  cout << "Введите " << v.size() << " элементов вектора x:" << endl;
  for (size_t i = 0; i < v.size(); i++)
    if (!readInt(v[i]))
    {
      cout << "Ввод вектора x прерван." << endl;
      return false;
    }
  return true;
}

// Демо данные: A - диагональная, B[i][j] = i + j + 1, x[i] = i + 1
void fillDemo(Matrix& a, Matrix& b, Vector& x)
{
  for (size_t i = 0; i < a.size(); i++)
  {
    for (size_t j = 0; j < a.size(); j++)
    {
      a[i][j] = (i == j) ? static_cast<int>(i + 1) : 0;
      b[i][j] = static_cast<int>(i + j + 1);
    }
    x[i] = static_cast<int>(i + 1);
  }
  cout << "Матрицы A и B, вектор x заполнены демо значениями." << endl;
  cout << "A - диагональная матрица с элементами 1, 2, ..., n на главной диагонали;" << endl;
  cout << "B[i][j] = i + j + 1, x[i] = i + 1 (индексы с нуля)." << endl;
}

void printMenu()
{
  cout << "\nМЕНЮ (как будто столовой)\n"
    << "  1  - показать A, B и x\n"
    << "  2  - задать матрицу A вручную\n"
    << "  3  - задать матрицу B вручную\n"
    << "  4  - задать вектор x вручную\n"
    << "  5  - заполнить A, B и x демонстрационными значениями\n"
    << "  6  - сложить A + B\n"
    << "  7  - вычесть A - B\n"
    << "  8  - умножение матриц A * B\n"
    << "  9  - умножение матрицы A или B на скаляр\n"
    << "  10 - умножение матрицы на вектор A * x\n"
    << "  11 - умножение матрицы на вектор B * x\n"
    << "  12 - сравнение матриц A и B\n"
    << "  0  - выход\n"
    << "" << endl;
}

void run(Matrix& a, Matrix& b, Vector& x)
{
  while (true)
  {
    printMenu();
    cout << "Выберите действие: ";
    int choice = -1;
    if (!readInt(choice))
    {
      if (cin.eof())
      {
        cout << "\nВвод завершён" << endl;
        break;
      }
      continue;
    }

    if (choice == 0)
    {
      cout << "Завершение работы" << endl;
      break;
    }

    try
    {
      switch (choice)
      {
      case 1:
        cout << "\nМатрица A:\n" << a;
        cout << "Матрица B:\n" << b;
        cout << "Вектор x: " << x << '\n';
        break;
      case 2:
        if (readMatrix("A", a))
          cout << "Матрица A заполнена." << endl;
        break;
      case 3:
        if (readMatrix("B", b))
          cout << "Матрица B заполнена." << endl;
        break;
      case 4:
        if (readVector(x))
          cout << "Вектор x заполнен." << endl;
        break;
      case 5:
        fillDemo(a, b, x);
        break;
      case 6:
      {
        Matrix c = a + b;
        cout << "\nA + B =\n" << c;
        break;
      }
      case 7:
      {
        Matrix c = a - b;
        cout << "\nA - B =\n" << c;
        break;
      }
      case 8:
      {
        Matrix c = a * b;
        cout << "\nA * B =\n" << c;
        break;
      }
      case 9:
      {
        int which = 0;
        int scalar = 0;
        cout << "Какую матрицу умножить на скаляр? (1 - A, 2 - B): ";
        if (!readInt(which))
          break;
        if (which != 1 && which != 2)
        {
          cout << "Ожидалось 1 или 2." << endl;
          break;
        }
        cout << "Введите целый скаляр: ";
        if (!readInt(scalar))
          break;
        if (which == 1)
        {
          Matrix c = a * scalar;
          cout << "\nA * " << scalar << " =\n" << c;
        }
        else
        {
          Matrix c = b * scalar;
          cout << "\nB * " << scalar << " =\n" << c;
        }
        break;
      }
      case 10:
      {
        Vector y = a * x;
        cout << "\nA * x =\n" << y << '\n';
        break;
      }
      case 11:
      {
        Vector y = b * x;
        cout << "\nB * x =\n" << y << '\n';
        break;
      }
      case 12:
        cout << "\nМатрицы A и B "
          << (a == b ? "равны." : "не равны.") << endl;
        break;
      default:
        cout << "Нет такого пункта меню." << endl;
        break;
      }
    }
    catch (const exception& e)
    {
      cout << "Ошибка выполнения операции: " << e.what() << endl;
    }
  }
}

int main()
{
#ifdef _WIN32
  ConsoleUtf8Guard consoleEncoding;
#endif
  cout << "Тестирование класса работы с матрицами" << endl;

  const size_t n = readSize();
  if (n == 0)
    return 0;

  try
  {
    Matrix a(n), b(n);
    Vector x(n);
    run(a, b, x);
  }
  catch (const exception& e)
  {
    cerr << "Критическая ошибка: " << e.what() << endl;
    return 1;
  }

  return 0;
}

