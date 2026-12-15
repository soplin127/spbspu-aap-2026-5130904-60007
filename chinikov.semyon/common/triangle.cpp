#include "triangle.hpp"
#include <algorithm>
#include <cmath>
#include <stdexcept>

chinikov::Triangle::Triangle(const point_t& a, const point_t& b, const point_t& c):
  a_(a),
  b_(b),
  c_(c)
{
  if (getArea() <= 0.0)
  {
    throw std::invalid_argument("Triangle vertices must be not collinear");
  }
}

double chinikov::Triangle::getArea() const
{
  constexpr double half = 0.5;
  return half * std::abs((a_.x - c_.x) * (b_.y - c_.y) - (b_.x - c_.x) * (a_.y - c_.y));
}

chinikov::rectangle_t chinikov::Triangle::getFrameRect() const
{
  constexpr double half_divisor = 2.0;
  const double min_x = std::min({a_.x, b_.x, c_.x});
  const double max_x = std::max({a_.x, b_.x, c_.x});
  const double min_y = std::min({a_.y, b_.y, c_.y});
  const double max_y = std::max({a_.y, b_.y, c_.y});
  const double width = max_x - min_x;
  const double height = max_y - min_y;
  const point_t center = {(max_x + min_x) / half_divisor, (max_y + min_y) / half_divisor};
  return {width, height, center};
}

void chinikov::Triangle::move(const point_t& pos)
{
  constexpr double vertices_count = 3.0;
  const point_t center = {(a_.x + b_.x + c_.x) / vertices_count, (a_.y + b_.y + c_.y) / vertices_count};
  move(pos.x - center.x, pos.y - center.y);
}

void chinikov::Triangle::move(double dx, double dy)
{
  a_.x += dx;
  a_.y += dy;
  b_.x += dx;
  b_.y += dy;
  c_.x += dx;
  c_.y += dy;
}

void chinikov::Triangle::scale(double factor)
{
  if (factor <= 0.0)
  {
    throw std::invalid_argument("Invalid scale factor");
  }
  constexpr double vertices_count = 3.0;
  const point_t center = {(a_.x + b_.x + c_.x) / vertices_count, (a_.y + b_.y + c_.y) / vertices_count};
  a_.x = center.x + (a_.x - center.x) * factor;
  a_.y = center.y + (a_.y - center.y) * factor;
  b_.x = center.x + (b_.x - center.x) * factor;
  b_.y = center.y + (b_.y - center.y) * factor;
  c_.x = center.x + (c_.x - center.x) * factor;
  c_.y = center.y + (c_.y - center.y) * factor;
}

chinikov::Shape* chinikov::Triangle::clone() const
{
  return new Triangle(*this);
}
