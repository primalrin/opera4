#pragma once
#include <type_traits>
#include <cmath>
#include <concepts>

template <class T>
concept scalar = std::is_arithmetic_v<T>;

template <scalar T>
struct Point
{
    T x{};
    T y{};
    Point() = default;
    Point(T x_, T y_) : x(x_), y(y_) {}
    Point(const Point &) = default;
    Point(Point &&) = default;
    Point &operator=(const Point &) = default;
    Point &operator=(Point &&) = default;
    T distance_to(const Point &other) const
    {
        T dx = x - other.x;
        T dy = y - other.y;
        using D = double;
        return static_cast<T>(std::hypot(static_cast<D>(dx), static_cast<D>(dy)));
    }
    bool operator==(const Point &other) const noexcept
    {
        return x == other.x && y == other.y;
    }
};
