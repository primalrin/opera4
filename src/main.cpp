#include <iostream>
#include "point.h"
#include "triangle.h"
#include "square.h"
#include "rectangle.h"
#include "array.h"
#include <memory>

int main()
{
    using T = double;
    Array<std::shared_ptr<Figure<T>>> arr;
    auto tri = std::make_shared<Triangle<T>>(Point<T>{0, 0}, 4.0, 3.0);
    auto sq = std::make_shared<Square<T>>(Point<T>{10, 0}, 2.0);
    auto rect = std::make_shared<Rectangle<T>>(Point<T>{-5, 0}, 4.0, 2.0);
    arr.push_back(tri);
    arr.push_back(sq);
    arr.push_back(rect);
    double total = 0;
    for (size_t i = 0; i < arr.size(); ++i)
    {
        auto &f = arr[i];
        std::cout << "Figure " << i << " center=" << f->center().x << "," << f->center().y << " area=" << f->area() << " verts=" << f->vertices_str() << "\n";
        total += f->area();
    }
    std::cout << "Total area=" << total << "\n";
    return 0;
}
