#include "gtest/gtest.h"
#include "point.h"
#include "triangle.h"
#include "square.h"
#include "rectangle.h"
#include "array.h"
#include <memory>

TEST(PointTest, Distance)
{
    Point<double> a{0, 0}, b{3, 4};
    EXPECT_DOUBLE_EQ(a.distance_to(b), 5.0);
}

TEST(TriangleTest, Area)
{
    Triangle<double> t(Point<double>{0, 0}, 4.0, 3.0);
    double expected = 4.0 * 3.0 / 2.0;
    EXPECT_NEAR(t.area(), expected, 1e-6);
}

TEST(SquareTest, Area)
{
    Square<double> s(Point<double>{0, 0}, 2.0);
    EXPECT_NEAR(s.area(), 4.0, 1e-6);
}

TEST(RectangleTest, Area)
{
    Rectangle<double> r(Point<double>{0, 0}, 4.0, 2.0);
    EXPECT_NEAR(r.area(), 8.0, 1e-6);
}

TEST(ArrayTest, PushRemoveTotal)
{
    Array<std::shared_ptr<Figure<double>>> arr;
    arr.push_back(std::make_shared<Triangle<double>>(Point<double>{0, 0}, 4.0, 3.0));
    arr.push_back(std::make_shared<Square<double>>(Point<double>{0, 0}, 2.0));
    arr.push_back(std::make_shared<Rectangle<double>>(Point<double>{0, 0}, 4.0, 2.0));
    double total = 0;
    for (size_t i = 0; i < arr.size(); ++i)
        total += arr[i]->area();
    double expected = 4.0 * 3.0 / 2.0 + 4.0 + 8.0;
    EXPECT_NEAR(total, expected, 1e-6);
    arr.remove_at(1);
    double total2 = 0;
    for (size_t i = 0; i < arr.size(); ++i)
        total2 += arr[i]->area();
    EXPECT_NEAR(total2, expected - 4.0, 1e-6);
}
