#pragma once
#include "figure.h"
#include <cmath>
#define _USE_MATH_DEFINES
#include <math.h>

template <scalar T>
class Triangle : public Figure<T>
{
public:
    Triangle() = default;
    Triangle(const Point<T> &center, T base, T height, T angle_deg = 0)
    {
        double ang = angle_deg * M_PI / 180.0;
        T half = base / 2;
        Point<T> p1{static_cast<T>(center.x - half), static_cast<T>(center.y)};
        Point<T> p2{static_cast<T>(center.x + half), static_cast<T>(center.y)};
        Point<T> p3{static_cast<T>(center.x), static_cast<T>(center.y + height)};
        auto rot = [&](Point<T> &p)
        {
            double cx = center.x, cy = center.y;
            double x = p.x - cx, y = p.y - cy;
            double rx = x * std::cos(ang) - y * std::sin(ang);
            double ry = x * std::sin(ang) + y * std::cos(ang);
            p.x = static_cast<T>(cx + rx);
            p.y = static_cast<T>(cy + ry);
        };
        rot(p1);
        rot(p2);
        rot(p3);
        this->verts.emplace_back(std::make_unique<Point<T>>(p1));
        this->verts.emplace_back(std::make_unique<Point<T>>(p2));
        this->verts.emplace_back(std::make_unique<Point<T>>(p3));
    }
    Triangle(const Triangle &o) : Figure<T>(o) {}
    Triangle &operator=(const Triangle &o)
    {
        Figure<T>::operator=(o);
        return *this;
    }
    std::unique_ptr<Figure<T>> clone() const override { return std::make_unique<Triangle>(*this); }
    double area() const override
    {
        if (this->verts.size() < 3)
            return 0.0;
        auto &A = *this->verts[0];
        auto &B = *this->verts[1];
        auto &C = *this->verts[2];
        double area = std::abs((double)(A.x * (B.y - C.y) + B.x * (C.y - A.y) + C.x * (A.y - B.y))) / 2.0;
        return area;
    }
};
