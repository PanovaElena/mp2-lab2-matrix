// ННГУ, ИИТММ, Курс "Алгоритмы и структуры данных"
//
// Copyright (c) Сысоев А.В.
//
//

#ifndef __TDynamicMatrix_H__
#define __TDynamicMatrix_H__

#include <iostream>
#include <cassert>
#include <stdexcept>
#include <algorithm> // для std::swap, std::copy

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
        if (size == 0)
            throw std::out_of_range("Vector size should be greater than zero");
        if (size > MAX_VECTOR_SIZE)
            throw std::out_of_range("Vector size is too large");
        pMem = new T[size]();
    }

    TDynamicVector(T* arr, size_t s) : sz(s), pMem(nullptr)
    {
        assert(arr != nullptr && "TDynamicVector ctor requires non-nullptr arg");
        if (s == 0)
            throw std::out_of_range("Vector size should be greater than zero");
        if (s > MAX_VECTOR_SIZE)
            throw std::out_of_range("Vector size is too large");
        pMem = new T[sz];
        std::copy(arr, arr + sz, pMem);
    }

    TDynamicVector(const TDynamicVector& v) : sz(v.sz), pMem(nullptr)
    {
        if (sz > 0) {
            pMem = new T[sz];
            std::copy(v.pMem, v.pMem + sz, pMem);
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
        pMem = nullptr;
        sz = 0;
    }

    TDynamicVector& operator=(const TDynamicVector& v)
    {
        if (this != &v)
        {
            // Создаем временную копию и меняемся с ней (идиома copy-and-swap)
            TDynamicVector temp(v);
            swap(*this, temp);
        }
        return *this;
    }

    TDynamicVector& operator=(TDynamicVector&& v) noexcept
    {
        if (this != &v)
        {
            delete[] pMem; // Освобождаем текущую память перед перемещением
            pMem = v.pMem;
            sz = v.sz;
            v.pMem = nullptr;
            v.sz = 0;
        }
        return *this;
    }

    size_t GetSize() const noexcept { return sz; }

    // индексация
    T& operator[](size_t ind)
    {
        if (ind >= sz)
            throw std::out_of_range("Index out of range");
        return pMem[ind];
    }
    const T& operator[](size_t ind) const
    {
        if (ind >= sz)
            throw std::out_of_range("Index out of range");
        return pMem[ind];
    }

    // индексация с контролем
    T& at(size_t ind)
    {
        if (ind >= sz)
            throw std::out_of_range("Index out of range");
        return pMem[ind];
    }
    const T& at(size_t ind) const
    {
        if (ind >= sz)
            throw std::out_of_range("Index out of range");
        return pMem[ind];
    }

    // сравнение
    bool operator==(const TDynamicVector& v) const noexcept
    {
        if (sz != v.sz) return false;
        for (size_t i = 0; i < sz; ++i)
            if (pMem[i] != v.pMem[i]) return false;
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
        for (size_t i = 0; i < sz; ++i)
            res.pMem[i] = pMem[i] + val;
        return res;
    }
    TDynamicVector operator-(double val) const
    {
        TDynamicVector res(sz);
        for (size_t i = 0; i < sz; ++i)
            res.pMem[i] = static_cast<T>(static_cast<double>(pMem[i]) - val);
        return res;
    }
    TDynamicVector operator*(double val) const
    {
        TDynamicVector res(sz);
        for (size_t i = 0; i < sz; ++i)
            res.pMem[i] = static_cast<T>(static_cast<double>(pMem[i]) * val);
        return res;
    }

    // векторные операции
    TDynamicVector operator+(const TDynamicVector& v) const
    {
        if (sz != v.sz)
            throw std::out_of_range("Vectors must have same size for addition");
        TDynamicVector res(sz);
        for (size_t i = 0; i < sz; ++i)
            res.pMem[i] = pMem[i] + v.pMem[i];
        return res;
    }
    TDynamicVector operator-(const TDynamicVector& v) const
    {
        if (sz != v.sz)
            throw std::out_of_range("Vectors must have same size for subtraction");
        TDynamicVector res(sz);
        for (size_t i = 0; i < sz; ++i)
            res.pMem[i] = pMem[i] - v.pMem[i];
        return res;
    }
    T operator*(const TDynamicVector& v) const
    {
        if (sz != v.sz)
            throw std::out_of_range("Vectors must have same size for dot product");
        T res{};
        for (size_t i = 0; i < sz; ++i)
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
            istr >> v.pMem[i];
        return istr;
    }
    friend std::ostream& operator<<(std::ostream& ostr, const TDynamicVector& v)
    {
        for (size_t i = 0; i < v.sz; i++)
            ostr << v.pMem[i] << ' ';
        return ostr;
    }
};


// Динамическая матрица - 
// шаблонная матрица на динамической памяти
template<typename T>
class TDynamicMatrix : private TDynamicVector<TDynamicVector<T>>
{
    using Base = TDynamicVector<TDynamicVector<T>>;
    using Base::pMem;
    using Base::sz;
public:
    TDynamicMatrix(size_t s = 1) : Base(s)
    {
        if (s > MAX_MATRIX_SIZE)
            throw std::out_of_range("Matrix size is too large");
        for (size_t i = 0; i < sz; i++)
            pMem[i] = TDynamicVector<T>(sz);
    }

    size_t GetSize() const noexcept { return sz; }

    TDynamicVector<T>& operator[](size_t ind)
    {
        if (ind >= sz)
            throw std::out_of_range("Index out of range");
        return pMem[ind];
    }

    const TDynamicVector<T>& operator[](size_t ind) const
    {
        if (ind >= sz)
            throw std::out_of_range("Index out of range");
        return pMem[ind];
    }

    // сравнение
    bool operator==(const TDynamicMatrix& m) const noexcept
    {
        if (sz != m.sz) return false;
        for (size_t i = 0; i < sz; ++i)
            if (!(pMem[i] == m.pMem[i])) return false;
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
        for (size_t i = 0; i < sz; ++i)
            for (size_t j = 0; j < sz; ++j)
                res.pMem[i][j] = pMem[i][j] * val;
        return res;
    }

    // матрично-векторные операции
    TDynamicVector<T> operator*(const TDynamicVector<T>& v) const
    {
        if (sz != v.GetSize())
            throw std::out_of_range("Matrix cols must equal vector size");
        TDynamicVector<T> res(sz);
        for (size_t i = 0; i < sz; ++i)
            res[i] = pMem[i] * v;
        return res;
    }

    // матрично-матричные операции
    TDynamicMatrix operator+(const TDynamicMatrix& m) const
    {
        if (sz != m.sz)
            throw std::out_of_range("Matrices must have same size for addition");
        TDynamicMatrix res(sz);
        for (size_t i = 0; i < sz; ++i)
            res.pMem[i] = pMem[i] + m.pMem[i];
        return res;
    }
    TDynamicMatrix operator-(const TDynamicMatrix& m) const
    {
        if (sz != m.sz)
            throw std::out_of_range("Matrices must have same size for subtraction");
        TDynamicMatrix res(sz);
        for (size_t i = 0; i < sz; ++i)
            res.pMem[i] = pMem[i] - m.pMem[i];
        return res;
    }
    TDynamicMatrix operator*(const TDynamicMatrix& m) const
    {
        if (sz != m.sz)
            throw std::out_of_range("Matrices must be square and same size for multiplication");
        TDynamicMatrix res(sz);
        for (size_t i = 0; i < sz; ++i)
            for (size_t j = 0; j < sz; ++j)
            {
                T sum{};
                for (size_t k = 0; k < sz; ++k)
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
        {
            ostr << v.pMem[i] << std::endl;
        }
        return ostr;
    }
};

#endif