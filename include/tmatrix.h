// ННГУ, ИИТММ, Курс "Алгоритмы и структуры данных"
//
// Copyright (c) Сысоев А.В.
//
//

#ifndef __TDynamicMatrix_H__
#define __TDynamicMatrix_H__

#include <iostream>
#include <stdexcept>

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
  TDynamicVector(size_t size = 1) : sz(size)
  {
    if (sz == 0 || sz > MAX_VECTOR_SIZE)
      throw std::out_of_range("Недопустимый размер вектора");
    pMem = new T[sz]{};
  }

  TDynamicVector(T* arr, size_t s) : TDynamicVector(s)
  {
    if (arr == nullptr)
      throw std::invalid_argument("Массив отсутствует");
    for (size_t i = 0; i < sz; ++i)
      pMem[i] = arr[i];
  }

  TDynamicVector(const TDynamicVector& v) : sz(v.sz), pMem(new T[sz]{})
  {
    try
    {
      for (size_t i = 0; i < sz; ++i)
        pMem[i] = v.pMem[i];
    }
    catch (...)
    {
      delete[] pMem;
      throw;
    }
  }

  TDynamicVector(TDynamicVector&& v) noexcept : sz(v.sz), pMem(v.pMem)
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
    if (this != &v)
    {
      TDynamicVector copy(v);
      swap(*this, copy);
    }
    return *this;
  }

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

  T& operator[](size_t ind)
  {
    return at(ind);
  }

  const T& operator[](size_t ind) const
  {
    return at(ind);
  }

  T& at(size_t ind)
  {
    if (ind >= sz)
      throw std::out_of_range("Индекс вне диапазона");
    return pMem[ind];
  }

  const T& at(size_t ind) const
  {
    if (ind >= sz)
      throw std::out_of_range("Индекс вне диапазона");
    return pMem[ind];
  }

  bool operator==(const TDynamicVector& v) const noexcept
  {
    if (sz != v.sz)
      return false;
    for (size_t i = 0; i < sz; ++i)
      if (!(pMem[i] == v.pMem[i]))
        return false;
    return true;
  }

  bool operator!=(const TDynamicVector& v) const noexcept
  {
    return !(*this == v);
  }

  TDynamicVector operator+(T val)
  {
    TDynamicVector result(*this);
    for (size_t i = 0; i < sz; ++i)
      result.pMem[i] = pMem[i] + val;
    return result;
  }

  TDynamicVector operator-(double val)
  {
    TDynamicVector result(*this);
    for (size_t i = 0; i < sz; ++i)
      result.pMem[i] = pMem[i] - val;
    return result;
  }

  TDynamicVector operator*(double val)
  {
    TDynamicVector result(*this);
    for (size_t i = 0; i < sz; ++i)
      result.pMem[i] = pMem[i] * val;
    return result;
  }

  TDynamicVector operator+(const TDynamicVector& v)
  {
    if (sz != v.sz)
      throw std::invalid_argument("Размеры векторов должны совпадать");
    TDynamicVector result(*this);
    for (size_t i = 0; i < sz; ++i)
      result.pMem[i] = pMem[i] + v.pMem[i];
    return result;
  }

  TDynamicVector operator-(const TDynamicVector& v)
  {
    if (sz != v.sz)
      throw std::invalid_argument("Размеры векторов должны совпадать");
    TDynamicVector result(*this);
    for (size_t i = 0; i < sz; ++i)
      result.pMem[i] = pMem[i] - v.pMem[i];
    return result;
  }

  T operator*(const TDynamicVector& v)
  {
    if (sz != v.sz)
      throw std::invalid_argument("Размеры векторов должны совпадать");
    T result{};
    for (size_t i = 0; i < sz; ++i)
      result = result + pMem[i] * v.pMem[i];
    return result;
  }

  friend void swap(TDynamicVector& lhs, TDynamicVector& rhs) noexcept
  {
    size_t size = lhs.sz;
    lhs.sz = rhs.sz;
    rhs.sz = size;

    T* memory = lhs.pMem;
    lhs.pMem = rhs.pMem;
    rhs.pMem = memory;
  }

  // ввод/вывод
  friend std::istream& operator>>(std::istream& istr, TDynamicVector& v)
  {
    for (size_t i = 0; i < v.sz && istr; ++i)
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
public:
  TDynamicMatrix(size_t s = 1)
    : TDynamicVector<TDynamicVector<T>>(CheckSize(s))
  {
    for (size_t i = 0; i < sz; ++i)
      pMem[i] = TDynamicVector<T>(sz);
  }

  using TDynamicVector<TDynamicVector<T>>::operator[];
  using TDynamicVector<TDynamicVector<T>>::size;

  bool operator==(const TDynamicMatrix& m) const noexcept
  {
    return TDynamicVector<TDynamicVector<T>>::operator==(m);
  }

  TDynamicMatrix<T> operator*(const T& val)
  {
    TDynamicMatrix result(*this);
    for (size_t i = 0; i < sz; ++i)
      for (size_t j = 0; j < sz; ++j)
        result[i][j] = pMem[i][j] * val;
    return result;
  }

  TDynamicVector<T> operator*(const TDynamicVector<T>& v)
  {
    if (sz != v.size())
      throw std::invalid_argument("Размеры матрицы и вектора должны совпадать");
    TDynamicVector<T> result(v);
    for (size_t i = 0; i < sz; ++i)
      result[i] = pMem[i] * v;
    return result;
  }

  TDynamicMatrix operator+(const TDynamicMatrix& m)
  {
    if (sz != m.sz)
      throw std::invalid_argument("Размеры матриц должны совпадать");
    TDynamicMatrix result(*this);
    for (size_t i = 0; i < sz; ++i)
      result[i] = pMem[i] + m.pMem[i];
    return result;
  }

  TDynamicMatrix operator-(const TDynamicMatrix& m)
  {
    if (sz != m.sz)
      throw std::invalid_argument("Размеры матриц должны совпадать");
    TDynamicMatrix result(*this);
    for (size_t i = 0; i < sz; ++i)
      result[i] = pMem[i] - m.pMem[i];
    return result;
  }

  TDynamicMatrix operator*(const TDynamicMatrix& m)
  {
    if (sz != m.sz)
      throw std::invalid_argument("Размеры матриц должны совпадать");
    TDynamicMatrix result(*this);
    for (size_t i = 0; i < sz; ++i)
      for (size_t j = 0; j < sz; ++j)
      {
        T sum{};
        for (size_t k = 0; k < sz; ++k)
          sum = sum + pMem[i][k] * m[k][j];
        result[i][j] = sum;
      }
    return result;
  }

  friend std::istream& operator>>(std::istream& istr, TDynamicMatrix& m)
  {
    for (size_t i = 0; i < m.sz && istr; ++i)
      istr >> m.pMem[i];
    return istr;
  }

  friend std::ostream& operator<<(std::ostream& ostr, const TDynamicMatrix& m)
  {
    for (size_t i = 0; i < m.sz; ++i)
      ostr << m.pMem[i] << '\n';
    return ostr;
  }

private:
  static size_t CheckSize(size_t size)
  {
    if (size == 0 || size > MAX_MATRIX_SIZE)
      throw std::out_of_range("Недопустимый размер матрицы");
    return size;
  }
};

#endif
