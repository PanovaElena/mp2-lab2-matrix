// ННГУ, ИИТММ, Курс "Алгоритмы и структуры данных"
//
// Copyright (c) Сысоев А.В.
//
//

#ifndef __TDynamicMatrix_H__
#define __TDynamicMatrix_H__

#include <iostream>
#include <algorithm>
#include <stdexcept>
#include <cassert>
#include <functional>
#include <thread>
#include <vector>

const int MAX_VECTOR_SIZE = 100000000;
const int MAX_MATRIX_SIZE = 10000;

// Динамический вектор - 
// шаблонный вектор на динамической памяти
template<typename T>
class TDynamicVector
{
protected:
  size_t sz;
  T* pMem;
public:
  TDynamicVector(size_t size = 1) : sz(size), pMem(nullptr)
  {
    if (sz == 0)
      throw std::out_of_range("Vector size should be greater than zero");
    if (sz > MAX_VECTOR_SIZE)
      throw std::out_of_range("Vector size exceeds maximum size");
    pMem = new T[sz]();// {}; // У типа T д.б. констуктор по умолчанию
  }
  TDynamicVector(T* arr, size_t s) : sz(s), pMem(nullptr)
  {
    assert(arr != nullptr && "TDynamicVector ctor requires non-nullptr arg");
    if (sz == 0)
      throw std::out_of_range("Vector size should be greater than zero");
    if (sz > MAX_VECTOR_SIZE)
      throw std::out_of_range("Vector size exceeds maximum size");
    pMem = new T[sz];
    std::copy(arr, arr + sz, pMem);
  }
  TDynamicVector(const TDynamicVector& v): sz(v.sz), pMem(nullptr)
  {
    pMem = new T[sz];
    std::copy(v.pMem, v.pMem + sz, pMem);
  }
  TDynamicVector(TDynamicVector&& v) noexcept: sz(v.sz), pMem(v.pMem)
  {
    v.sz = 0;
    v.pMem = nullptr;
  }
  ~TDynamicVector()
  {
    delete[] pMem;
  }
  TDynamicVector& operator=(const TDynamicVector& v)
  {
    if (this == &v)
      return *this;
    TDynamicVector tmp(v);
    swap(*this, tmp);
    return *this;
  }
  TDynamicVector& operator=(TDynamicVector&& v) noexcept
  {
    if (this != &v)
      swap(*this, v);
    return *this;
  }

  size_t size() const noexcept { return sz; }

  // индексация
  T& operator[](size_t ind)
  {
    return pMem[ind];
  }
  const T& operator[](size_t ind) const
  {
    return pMem[ind];
  }
  // индексация с контролем
  T& at(size_t ind)
  {
    if (ind >= sz)
      throw std::out_of_range("Index is out of range");
    return pMem[ind];
  }
  const T& at(size_t ind) const
  {
    if (ind >= sz)
      throw std::out_of_range("Index is out of range");
    return pMem[ind];
  }

  // сравнение
  bool operator==(const TDynamicVector& v) const noexcept
  {
    if (sz != v.sz)
      return false;
    for (size_t i = 0; i < sz; i++)
      if (!(pMem[i] == v.pMem[i]))
        return false;
    return true;
  }
  bool operator!=(const TDynamicVector& v) const noexcept
  {
    return !(*this == v);
  }

  // скалярные операции
  TDynamicVector operator+(T val) const
  {
    TDynamicVector res(sz);
    for (size_t i = 0; i < sz; i++)
      res.pMem[i] = pMem[i] + val;
    return res;
  }
  TDynamicVector operator-(double val) const
  {
    TDynamicVector res(sz);
    for (size_t i = 0; i < sz; i++)
      res.pMem[i] = static_cast<T>(pMem[i] - val);
    return res;
  }
  TDynamicVector operator*(double val) const
  {
    TDynamicVector res(sz);
    for (size_t i = 0; i < sz; i++)
      res.pMem[i] = static_cast<T>(pMem[i] * val);
    return res;
  }

  // векторные операции
  TDynamicVector operator+(const TDynamicVector& v) const
  {
    if (sz != v.sz)
      throw std::invalid_argument("Vectors must have equal sizes");
    TDynamicVector res(sz);
    for (size_t i = 0; i < sz; i++)
      res.pMem[i] = pMem[i] + v.pMem[i];
    return res;
  }
  TDynamicVector operator-(const TDynamicVector& v) const
  {
    if (sz != v.sz)
      throw std::invalid_argument("Vectors must have equal sizes");
    TDynamicVector res(sz);
    for (size_t i = 0; i < sz; i++)
      res.pMem[i] = pMem[i] - v.pMem[i];
    return res;
  }
  T operator*(const TDynamicVector& v) const //noexcept(noexcept(T()))
  {
    if (sz != v.sz)
      throw std::invalid_argument("Vectors must have equal sizes");
    T res = T();
    for (size_t i = 0; i < sz; i++)
      res = res + pMem[i] * v.pMem[i];
    return res;
  }

  friend void swap(TDynamicVector& lhs, TDynamicVector& rhs) noexcept
  {
    std::swap(lhs.sz, rhs.sz);
    std::swap(lhs.pMem, rhs.pMem);
  }

  // ввод/вывод
  friend std::istream& operator>>(std::istream& istr, TDynamicVector& v)
  {
    for (size_t i = 0; i < v.sz; i++)
      istr >> v.pMem[i]; // требуется оператор>> для типа T
    return istr;
  }
  friend std::ostream& operator<<(std::ostream& ostr, const TDynamicVector& v)
  {
    for (size_t i = 0; i < v.sz; i++)
      ostr << v.pMem[i] << ' '; // требуется оператор<< для типа T
    return ostr;
  }
};


// Динамическая матрица - 
// шаблонная матрица на динамической памяти
template<typename T>
class TDynamicMatrix : private TDynamicVector<TDynamicVector<T>>
{
  using TDynamicVector<TDynamicVector<T>>::pMem;
  using TDynamicVector<TDynamicVector<T>>::sz;
  // Считает строки результата с номера from до to
  // Порядок циклов i-k-j: внутренний цикл идёт вдоль строк, а они лежат в памяти подряд.
  void multiplyRows(const TDynamicMatrix& m, TDynamicMatrix& res, size_t from, size_t to) const
  {
    for (size_t i = from; i < to; i++)
      for (size_t k = 0; k < sz; k++)
      {
        T r_ik = pMem[i][k];
        for (size_t j = 0; j < sz; j++)
          res.pMem[i][j] = res.pMem[i][j] + r_ik * m.pMem[k][j];
      }
  }
public:
  TDynamicMatrix(size_t s = 1) : TDynamicVector<TDynamicVector<T>>(s)
  {
    if (s == 0)
      throw std::out_of_range("Matrix size should be greater than zero");
    if (s > MAX_MATRIX_SIZE)
      throw std::out_of_range("Matrix size exceeds maximum size");
    for (size_t i = 0; i < sz; i++)
      pMem[i] = TDynamicVector<T>(sz);
  }

  using TDynamicVector<TDynamicVector<T>>::operator[];
  using TDynamicVector<TDynamicVector<T>>::at;
  using TDynamicVector<TDynamicVector<T>>::size;

  // сравнение
  bool operator==(const TDynamicMatrix& m) const noexcept
  {
    if (sz != m.sz)
      return false;
    for (size_t i = 0; i < sz; i++)
      if (pMem[i] != m.pMem[i])
        return false;
    return true;
  }

  bool operator!=(const TDynamicMatrix& m) const noexcept
  {
    return !(*this == m);
  }

  // матрично-скалярные операции
  TDynamicMatrix<T> operator*(const T& val) const
  {
    TDynamicMatrix<T> res(sz);
    for (size_t i = 0; i < sz; i++)
      res.pMem[i] = pMem[i] * val;
    return res;
  }

  // матрично-векторные операции
  TDynamicVector<T> operator*(const TDynamicVector<T>& v) const
  {
    if (sz != v.size())
      throw std::invalid_argument("Matrix and vector sizes do not match");
    TDynamicVector<T> res(sz);
    for (size_t i = 0; i < sz; i++)
    {
      res[i] = pMem[i] * v;
    }
    return res;
  }

  // матрично-матричные операции
  TDynamicMatrix operator+(const TDynamicMatrix& m) const
  {
    if (sz != m.sz)
      throw std::invalid_argument("Matrices must have equal sizes for addition");
    TDynamicMatrix res(sz);
    for (size_t i = 0; i < sz; i++)
    {
      res.pMem[i] = pMem[i] + m.pMem[i];
    }
    return res;
  }
  TDynamicMatrix operator-(const TDynamicMatrix& m) const
  {
    if (sz != m.sz)
      throw std::invalid_argument("Matrices must have equal sizes for subtraction");
    TDynamicMatrix res(sz);
    for (size_t i = 0; i < sz; i++)
    {
      res.pMem[i] = pMem[i] - m.pMem[i];
    }
    return res;
  }

  // умножение матриц в несколько потоков
  // threadCount - сколько потоков использовать
  // строки результата делятся между потоками: каждый поток считает свои строки
  // поэтому потоки не пишут в одни и те же ячейки и друг другу не мешают
  TDynamicMatrix multiply(const TDynamicMatrix& m, size_t threadCount) const
  {
    if (sz != m.sz)
      throw std::invalid_argument("Matrices must have equal sizes for multiplication");
    if (threadCount == 0)
      threadCount = 1;
    if (threadCount > sz)
      threadCount = sz; // потоков больше, чем строк, не нужно

    TDynamicMatrix res(sz);
    if (threadCount == 1)
    {
      multiplyRows(m, res, 0, sz);
      return res;
    }

    std::vector<std::thread> threads;
    size_t rowsPerThread = sz / threadCount; // базовое число строк на поток
    size_t extra = sz % threadCount; // первые extra потоков берут по одной лишней строке
    size_t from = 0;
    for (size_t t = 0; t < threadCount; t++)
    {
      size_t to = from + rowsPerThread + (t < extra ? 1 : 0);
      threads.emplace_back(&TDynamicMatrix::multiplyRows, this, std::cref(m), std::ref(res), from, to);
      from = to;
    }
    for (size_t t = 0; t < threads.size(); t++)
      threads[t].join(); // ждём, пока все потоки закончат
    return res;
  }

  TDynamicMatrix operator*(const TDynamicMatrix& m) const
  {
    size_t threadCount = std::thread::hardware_concurrency();
    if (sz < 100)
      threadCount = 1;
    return multiply(m, threadCount);
  }

  // ввод/вывод
  friend std::istream& operator>>(std::istream& istr, TDynamicMatrix& v)
  {
    for (size_t i = 0; i < v.sz; i++)
      istr >> v.pMem[i];
    return istr;
  }
  friend std::ostream& operator<<(std::ostream& ostr, const TDynamicMatrix& v)
  {
    for (size_t i = 0; i < v.sz; i++)
      ostr << v.pMem[i] << std::endl;
    return ostr;
  }
};

#endif
