#pragma once

#include <iostream>
#include <string>
#include "../log/log.hpp"

template <typename T>
class Vector
{
    int size_;
    T* coords_;

public:
// Constructors
    Vector(int size = 3) : size_(size)
    {
        coords_ = new T[size_]();
        log("Log", "");
    }

    Vector(const Vector<T>& other) : size_(other.size_)
    {
        coords_ = new T[size_];
        for (int i = 0; i < size_; ++i)
            coords_[i] = other.coords_[i];
        log("Log", "");
    }

// Destructor
    ~Vector()
    {
        delete[] coords_;
    }

// Operators
    Vector<T>& operator=(const Vector<T>& other)
    {
        if (this == &other) return *this;

        delete[] coords_;
        size_ = other.size_;
        coords_ = new T[size_];
        for (int i = 0; i < size_; ++i)
            coords_[i] = other.coords_[i];

        return *this;
    }

    Vector<T> operator+(const Vector<T>& other) const
    {
        Vector<T> res(size_);
        for (int i = 0; i < size_; ++i)
            res.coords_[i] = coords_[i] + other.coords_[i];
        return res;
    }

    Vector<T> operator-(const Vector<T>& other) const
    {
        Vector<T> res(size_);
        for (int i = 0; i < size_; ++i)
            res.coords_[i] = coords_[i] - other.coords_[i];
        return res;
    }

    T operator*(const Vector<T>& other) const
    {
        T sum = T();
        for (int i = 0; i < size_; ++i)
            sum += coords_[i] * other.coords_[i];
        return sum;
    }
    

// Iostream is friend
    friend std::ostream& operator<<(std::ostream& out, const Vector<T>& v)
    {
        out << "(";
        for (int i = 0; i < v.size_; ++i)
            out << v.coords_[i] << (i < v.size_ - 1 ? ", " : "");
        return out << ")";
    }

    friend std::istream& operator>>(std::istream& in, Vector<T>& v)
    {
        std::cout << "Enter " << v.size_ << " elements: ";
        for (int i = 0; i < v.size_; ++i)
            in >> v.coords_[i];
        return in;
    }
};

// String
template <>
inline Vector<std::string> Vector<std::string>::operator-(const Vector<std::string>& other) const
{
    Vector<std::string> res(size_);
    for (int i = 0; i < size_; ++i)
    {
        res.coords_[i] = coords_[i];
        size_t pos = res.coords_[i].find(other.coords_[i]);
        if (pos != std::string::npos)
            res.coords_[i].erase(pos, other.coords_[i].length());
    }
    return res;
}

template <>
inline std::string Vector<std::string>::operator*(const Vector<std::string>& other) const
{
    std::string res;
    for (int i = 0; i < size_; ++i)
        res += coords_[i] + other.coords_[i] + " ";
    return res;
}
