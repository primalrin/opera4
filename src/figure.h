#pragma once
#include "point.h"
#include <vector>
#include <memory>
#include <sstream>
#include <cmath>
#include <string>

template <scalar T>
class Figure
{
public:
    std::vector<std::unique_ptr<Point<T>>> verts;
    Figure() = default;
    Figure(const Figure &other)
    {
        verts.reserve(other.verts.size());
        for (auto &p : other.verts)
            verts.emplace_back(std::make_unique<Point<T>>(*p));
    }
    Figure &operator=(const Figure &other)
    {
        if (this == &other)
            return *this;
        verts.clear();
        verts.reserve(other.verts.size());
        for (auto &p : other.verts)
            verts.emplace_back(std::make_unique<Point<T>>(*p));
        return *this;
    }
    Figure(Figure &&) = default;
    Figure &operator=(Figure &&) = default;
    virtual ~Figure() = default;
    virtual double area() const = 0;
    virtual std::unique_ptr<Figure> clone() const = 0;
    Point<T> center() const
    {
        T sx{};
        T sy{};
        for (auto &p : verts)
        {
            sx += p->x;
            sy += p->y;
        }
        T n = static_cast<T>(verts.size());
        return Point<T>(sx / n, sy / n);
    }
    std::string vertices_str() const
    {
        std::ostringstream os;
        for (auto &p : verts)
            os << '(' << p->x << ',' << p->y << ") ";
        return os.str();
    }
    bool operator==(const Figure &other) const
    {
        double a = area();
        double b = other.area();
        return std::abs(a - b) < 1e-6;
    }
    explicit operator double() const { return area(); }
};
