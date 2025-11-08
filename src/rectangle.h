#pragma once
#include "figure.h"
#include <cmath>
#define _USE_MATH_DEFINES
#include <math.h>
#include <array>

template <scalar T>
class Rectangle : public Figure<T>
{
public:
    Rectangle() = default;
    Rectangle(const Point<T> &center, T width, T height, T angle_deg = 0)
    {
        double ang = angle_deg * M_PI / 180.0;
        T hx = width / 2, hy = height / 2;
        std::array<Point<T>, 4> pts{
            Point<T>{-hx, -hy}, Point<T>{hx, -hy}, Point<T>{hx, hy}, Point<T>{-hx, hy}};
        for (auto &p : pts)
        {
            double x = p.x, y = p.y;
            double rx = x * std::cos(ang) - y * std::sin(ang);
            double ry = x * std::sin(ang) + y * std::cos(ang);
            this->verts.emplace_back(std::make_unique<Point<T>>(static_cast<T>(center.x + rx), static_cast<T>(center.y + ry)));
        }
    }
    Rectangle(const Rectangle &o) : Figure<T>(o) {}
    Rectangle &operator=(const Rectangle &o)
    {
        Figure<T>::operator=(o);
        return *this;
    }
    std::unique_ptr<Figure<T>> clone() const override { return std::make_unique<Rectangle>(*this); }
    double area() const override
    {
        if (this->verts.size() < 4)
            return 0.0;
        double sum = 0;
        size_t n = this->verts.size();
        for (size_t i = 0; i < n; i++)
        {
            auto &A = *this->verts[i];
            auto &B = *this->verts[(i + 1) % n];
            sum += static_cast<double>(A.x) * B.y - static_cast<double>(B.x) * A.y;
        }
        return std::abs(sum) / 2.0;
    }
};
