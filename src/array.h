#pragma once
#include <memory>
#include <stdexcept>
#include <utility>
#include <numeric>
#include <type_traits>

template <class T>
class Array
{
public:
    Array() : sz(0), cap(0) {}
    Array(size_t n) : sz(n), cap(n)
    {
        data = std::shared_ptr<T[]>(new T[cap]);
    }
    size_t size() const noexcept { return sz; }
    size_t capacity() const noexcept { return cap; }
    T &operator[](size_t i)
    {
        if (i >= sz)
            throw std::out_of_range("idx");
        return data.get()[i];
    }
    const T &operator[](size_t i) const
    {
        if (i >= sz)
            throw std::out_of_range("idx");
        return data.get()[i];
    }
    void push_back(T value)
    {
        if (sz == cap)
            reserve(std::max<size_t>(1, cap * 2));
        data.get()[sz++] = std::move(value);
    }
    void reserve(size_t newcap)
    {
        if (newcap <= cap)
            return;
        std::shared_ptr<T[]> newdata(new T[newcap]);
        for (size_t i = 0; i < sz; i++)
        {
            newdata[i] = std::move(data.get()[i]);
        }
        data = std::move(newdata);
        cap = newcap;
    }
    void remove_at(size_t idx)
    {
        if (idx >= sz)
            throw std::out_of_range("idx");
        for (size_t i = idx; i + 1 < sz; i++)
            data.get()[i] = std::move(data.get()[i + 1]);
        --sz;
    }

private:
    std::shared_ptr<T[]> data;
    size_t sz;
    size_t cap;
};
