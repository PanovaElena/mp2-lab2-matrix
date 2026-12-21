// ННГУ, ИИТММ, Курс "Алгоритмы и структуры данных"
//
// Copyright (c) Сысоев А.В.
//
//

#ifndef __TDynamicMatrix_H__
#define __TDynamicMatrix_H__

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <iostream>
#include <stdexcept>
#include <utility>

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

  // индекс в [0, sz)
  void checkIndex(size_t ind) const
  {
    if (ind >= sz)
      throw std::out_of_range("Vector index is out of range"); //В шаблоне на английском поэтому я тоже все делал на английском
  }
public:
  TDynamicVector(size_t size = 1) : sz(size)
  {
    if (sz == 0)
      throw std::out_of_range("Vector size should be greater than zero");
    if (sz > static_cast<size_t>(MAX_VECTOR_SIZE))
      throw std::out_of_range("Vector size is too large");
    pMem = new T[sz]();// {}; // У типа T д.б. констуктор по умолчанию
  }
  TDynamicVector(T* arr, size_t s) : sz(s)
  {
    assert(arr != nullptr && "TDynamicVector ctor requires non-nullptr arg");
    if (sz == 0)
      throw std::out_of_range("Vector size should be greater than zero");
    if (sz > static_cast<size_t>(MAX_VECTOR_SIZE))
      throw std::out_of_range("Vector size is too large");
    if (arr == nullptr)
      throw std::invalid_argument("TDynamicVector ctor requires non-nullptr arg");
    pMem = new T[sz];
    std::copy(arr, arr + sz, pMem);
  }
  // Конструктор копирования
  TDynamicVector(const TDynamicVector& v) : sz(v.sz), pMem(new T[v.sz])
  {
    if (sz > 0)
      std::copy(v.pMem, v.pMem + sz, pMem);
  }
  // Конструктор перемещения
  TDynamicVector(TDynamicVector&& v) noexcept : sz(v.sz), pMem(v.pMem)
  {
    v.sz = 0;
    v.pMem = nullptr;
  }
  ~TDynamicVector()
  {
    delete[] pMem;
  }
  // Копирующее присваивание (сделал конечно же через copy swap)
  TDynamicVector& operator=(const TDynamicVector& v)
  {
    if (this != &v)
    {
      TDynamicVector copy(v);
      swap(*this, copy);
    }
    return *this;
  }
  // Перемещающее присваивание
  TDynamicVector& operator=(TDynamicVector&& v) noexcept
  {
    if (this != &v)
    {
      delete[] pMem;
      sz = v.sz;
      pMem = v.pMem;
      v.sz = 0;
      v.pMem = nullptr;
    }
    return *this;
  }

  size_t size() const noexcept { return sz; }

  // индексация
  T& operator[](size_t ind)
  {
    checkIndex(ind);
    return pMem[ind];
  }
  const T& operator[](size_t ind) const
  {
    checkIndex(ind);
    return pMem[ind];
  }
  // индексация с контролем
  T& at(size_t ind)
  {
    checkIndex(ind);
    return pMem[ind];
  }
  const T& at(size_t ind) const
  {
    checkIndex(ind);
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
  TDynamicVector operator+(T val)
  {
    TDynamicVector res(sz);
    for (size_t i = 0; i < sz; i++)
      res.pMem[i] = pMem[i] + val;
    return res;
  }
  TDynamicVector operator-(double val)
  {
    TDynamicVector res(sz);
    for (size_t i = 0; i < sz; i++)
      res.pMem[i] = pMem[i] - val;
    return res;
  }
  TDynamicVector operator*(double val)
  {
    TDynamicVector res(sz);
    for (size_t i = 0; i < sz; i++)
      res.pMem[i] = pMem[i] * val;
    return res;
  }

  // векторные операции
  TDynamicVector operator+(const TDynamicVector& v)
  {
    if (sz != v.sz)
      throw std::invalid_argument("Vectors have different sizes"); //В шаблоне на английском поэтому я тоже все делал на английском
    TDynamicVector res(sz);
    for (size_t i = 0; i < sz; i++)
      res.pMem[i] = pMem[i] + v.pMem[i];
    return res;
  }
  TDynamicVector operator-(const TDynamicVector& v)
  {
    if (sz != v.sz)
      throw std::invalid_argument("Vectors have different sizes");
    TDynamicVector res(sz);
    for (size_t i = 0; i < sz; i++)
      res.pMem[i] = pMem[i] - v.pMem[i];
    return res;
  }
  // Скалярное произведение векторов
  T operator*(const TDynamicVector& v) //noexcept(noexcept(T()))
  {
    if (sz != v.sz)
      throw std::invalid_argument("Vectors have different sizes");
    T result{};
    for (size_t i = 0; i < sz; i++)
      result = result + pMem[i] * v.pMem[i];
    return result;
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

  // Размер проверяется до того, как базовый класс выделяет память
  static size_t checkSize(size_t s)
  {
    if (s == 0)
      throw std::out_of_range("Matrix size should be greater than zero");
    if (s > static_cast<size_t>(MAX_MATRIX_SIZE))
      throw std::out_of_range("Matrix size is too large");
    return s;
  }
public:
  TDynamicMatrix(size_t s = 1) : TDynamicVector<TDynamicVector<T>>(checkSize(s))
  {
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
      if (!(pMem[i] == m.pMem[i]))
        return false;
    return true;
  }
  bool operator!=(const TDynamicMatrix& m) const noexcept
  {
    return !(*this == m);
  }

  // матрично-скалярные операции
  TDynamicMatrix<T> operator*(const T& val)
  {
    TDynamicMatrix<T> res(sz);
    for (size_t i = 0; i < sz; i++)
      for (size_t j = 0; j < sz; j++)
        res.pMem[i][j] = pMem[i][j] * val;
    return res;
  }

  // матрично-векторные операции
  TDynamicVector<T> operator*(const TDynamicVector<T>& v)
  {
    if (v.size() != sz)
      throw std::invalid_argument("Matrix and vector sizes do not match");
    TDynamicVector<T> res(sz);
    for (size_t i = 0; i < sz; i++)
      res[i] = pMem[i] * v; // строка матрицы x вектор
    return res;
  }

  // матрично-матричные операции
  TDynamicMatrix operator+(const TDynamicMatrix& m)
  {
    // каждая строка это сумма соотв. строк-векторов
    if (sz != m.sz)
      throw std::invalid_argument("Matrices have different sizes");
    TDynamicMatrix res(sz);
    for (size_t i = 0; i < sz; i++)
      res.pMem[i] = pMem[i] + m.pMem[i];
    return res;
  }
  TDynamicMatrix operator-(const TDynamicMatrix& m)
  {
    if (sz != m.sz)
      throw std::invalid_argument("Matrices have different sizes");
    TDynamicMatrix res(sz);
    for (size_t i = 0; i < sz; i++)
      res.pMem[i] = pMem[i] - m.pMem[i];
    return res;
  }
  TDynamicMatrix operator*(const TDynamicMatrix& m)
  {
    if (sz != m.sz)
      throw std::invalid_argument("Matrices have different sizes");
    size_t n = sz;
    TDynamicMatrix res(n);
    for (size_t i = 0; i < n; i++)
      for (size_t j = 0; j < n; j++)
      {
        T sum{};
        for (size_t k = 0; k < n; k++)
          sum = sum + pMem[i][k] * m.pMem[k][j];
        res.pMem[i][j] = sum;
      }
    return res;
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
      ostr << v.pMem[i] << '\n';
    return ostr;
  }
};

#endif
