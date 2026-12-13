#include "triangle.hpp"
#include <cmath>
#include <algorithm>

namespace sapozhkov
{
  Triangle::Triangle(point_t a, point_t b, point_t c):
    a_{a},
    b_{b},
    c_{c}
  {}

  point_t Triangle::center() const
  {
    return {(a_.x + b_.x + c_.x) / 3, (a_.y + b_.y + c_.y) / 3};
  }

  double Triangle::getArea() const
  {
    return (std::abs((b_.x - a_.x) * (c_.y - a_.y) - (c_.x - a_.x) * (b_.y - a_.y))) / 2;
  }

  rectangle_t Triangle::getFrameRect() const
  {
    const double minX = std::min({a_.x, b_.x, c_.x});
    const double maxX = std::max({a_.x, b_.x, c_.x});
    const double minY = std::min({a_.y, b_.y, c_.y});
    const double maxY = std::max({a_.y, b_.y, c_.y});
    const double width = maxX - minX;
    const double height = maxY - minY;
    return {width, height, point_t{(minX + maxX) / 2, (minY + maxY) / 2}};
  }

  void Triangle::move(double dx, double dy)
  {
    a_.x += dx;
    a_.y += dy;
    b_.x += dx;
    b_.y += dy;
    c_.x += dx;
    c_.y += dy;
  }

  void Triangle::move(point_t p)
  {
    const point_t c = center();
    const double dx = p.x - c.x;
    const double dy = p.y - c.y;
    move(dx, dy);
  }

  void Triangle::scale(double k)
  {
    const point_t centr = center();
    a_.x = centr.x + (a_.x - centr.x) * k;
    a_.y = centr.y + (a_.y - centr.y) * k;
    b_.x = centr.x + (b_.x - centr.x) * k;
    b_.y = centr.y + (b_.y - centr.y) * k;
    c_.x = centr.x + (c_.x - centr.x) * k;
    c_.y = centr.y + (c_.y - centr.y) * k;
  }

  Shape* Triangle::clone() const
  {
    return new Triangle(*this);
  }
}
