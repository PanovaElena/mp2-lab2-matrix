#ifndef __TDynamicMatrix_H__
#define __TDynamicMatrix_H__

#include <iostream>
#include <stdexcept>
#include <cassert>
#include <algorithm>

const int MAX_VECTOR_SIZE = 100000000;
const int MAX_MATRIX_SIZE = 10000;

// Динамический вектор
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
            throw std::out_of_range("Vector size out of range");
        pMem = new T[sz]();
    }
    TDynamicVector(T* arr, size_t s) : sz(s)
    {
        assert(arr != nullptr && "TDynamicVector ctor requires non-nullptr arg");
        if (sz == 0 || sz > MAX_VECTOR_SIZE)
            throw std::out_of_range("Vector size out of range");
        pMem = new T[sz];
        std::copy(arr, arr + sz, pMem);
    }
    TDynamicVector(const TDynamicVector& v) : sz(v.sz)
    {
        pMem = new T[sz];
        for (size_t i = 0; i < sz; i++)
            pMem[i] = v.pMem[i];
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
        if (this == &v) return *this;
        delete[] pMem;
        sz = v.sz;
        pMem = new T[sz];
        for (size_t i = 0; i < sz; i++)
            pMem[i] = v.pMem[i];
        return *this;
    }
    TDynamicVector& operator=(TDynamicVector&& v) noexcept
    {
        if (this == &v) return *this;
        delete[] pMem;
        sz = v.sz;
        pMem = v.pMem;
        v.sz = 0;
        v.pMem = nullptr;
        return *this;
    }

    size_t size() const noexcept { return sz; }

    T& operator[](size_t ind)
    {
        return pMem[ind];
    }
    const T& operator[](size_t ind) const
    {
        return pMem[ind];
    }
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

    bool operator==(const TDynamicVector& v) const noexcept
    {
        if (sz != v.sz) return false;
        for (size_t i = 0; i < sz; i++)
            if (pMem[i] != v.pMem[i]) return false;
        return true;
    }
    bool operator!=(const TDynamicVector& v) const noexcept
    {
        return !(*this == v);
    }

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

    TDynamicVector operator+(const TDynamicVector& v)
    {
        if (sz != v.sz) throw std::out_of_range("Sizes differ");
        TDynamicVector res(sz);
        for (size_t i = 0; i < sz; i++)
            res.pMem[i] = pMem[i] + v.pMem[i];
        return res;
    }
    TDynamicVector operator-(const TDynamicVector& v)
    {
        if (sz != v.sz) throw std::out_of_range("Sizes differ");
        TDynamicVector res(sz);
        for (size_t i = 0; i < sz; i++)
            res.pMem[i] = pMem[i] - v.pMem[i];
        return res;
    }
    T operator*(const TDynamicVector& v)
    {
        if (sz != v.sz) throw std::out_of_range("Sizes differ");
        T sum = T();
        for (size_t i = 0; i < sz; i++)
            sum += pMem[i] * v.pMem[i];
        return sum;
    }

    friend void swap(TDynamicVector& lhs, TDynamicVector& rhs) noexcept
    {
        std::swap(lhs.sz, rhs.sz);
        std::swap(lhs.pMem, rhs.pMem);
    }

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

// Динамическая матрица
template<typename T>
class TDynamicMatrix : private TDynamicVector<TDynamicVector<T>>
{
    using Base = TDynamicVector<TDynamicVector<T>>;
    using Base::pMem;
    using Base::sz;

public:
    using Base::at;
    using Base::size;

    TDynamicMatrix(size_t s = 1) : Base(s)
    {
        if (s == 0 || s > MAX_MATRIX_SIZE)
            throw std::out_of_range("Matrix size out of range");
        for (size_t i = 0; i < sz; i++)
            pMem[i] = TDynamicVector<T>(sz);
    }

    // Явный конструктор копирования, чтобы копировать матрицу корректно
    TDynamicMatrix(const TDynamicMatrix& m) : Base(m)
    {
    }

    TDynamicMatrix& operator=(const TDynamicMatrix& m)
    {
        Base::operator=(m);
        return *this;
    }

    TDynamicMatrix(TDynamicMatrix&& m) noexcept : Base(std::move(m))
    {
    }

    TDynamicMatrix& operator=(TDynamicMatrix&& m) noexcept
    {
        Base::operator=(std::move(m));
        return *this;
    }

    using Base::operator[];

    bool operator==(const TDynamicMatrix& m) const noexcept
    {
        return Base::operator==(m);
    }
    bool operator!=(const TDynamicMatrix& m) const noexcept
    {
        return !(*this == m);
    }

    TDynamicMatrix<T> operator*(const T& val)
    {
        TDynamicMatrix<T> res(sz);
        for (size_t i = 0; i < sz; i++)
            for (size_t j = 0; j < sz; j++)
                res[i][j] = pMem[i][j] * val;
        return res;
    }

    TDynamicVector<T> operator*(const TDynamicVector<T>& v)
    {
        if (sz != v.size()) throw std::out_of_range("Sizes differ");
        TDynamicVector<T> res(sz);
        for (size_t i = 0; i < sz; i++) {
            T sum = T();
            for (size_t j = 0; j < sz; j++)
                sum += pMem[i][j] * v[j];
            res[i] = sum;
        }
        return res;
    }

    TDynamicMatrix operator+(const TDynamicMatrix& m)
    {
        if (sz != m.sz) throw std::out_of_range("Sizes differ");
        TDynamicMatrix res(sz);
        for (size_t i = 0; i < sz; i++)
            for (size_t j = 0; j < sz; j++)
                res[i][j] = pMem[i][j] + m[i][j];
        return res;
    }
    TDynamicMatrix operator-(const TDynamicMatrix& m)
    {
        if (sz != m.sz) throw std::out_of_range("Sizes differ");
        TDynamicMatrix res(sz);
        for (size_t i = 0; i < sz; i++)
            for (size_t j = 0; j < sz; j++)
                res[i][j] = pMem[i][j] - m[i][j];
        return res;
    }
    TDynamicMatrix operator*(const TDynamicMatrix& m)
    {
        if (sz != m.sz) throw std::out_of_range("Sizes differ");
        TDynamicMatrix res(sz);
        for (size_t i = 0; i < sz; i++)
            for (size_t j = 0; j < sz; j++) {
                T sum = T();
                for (size_t k = 0; k < sz; k++)
                    sum += pMem[i][k] * m[k][j];
                res[i][j] = sum;
            }
        return res;
    }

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