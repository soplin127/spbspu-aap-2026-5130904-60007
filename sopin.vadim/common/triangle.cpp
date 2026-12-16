#include "triangle.hpp"
#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace
{
  sopin::point_t scalePoint(const sopin::point_t& point, const sopin::point_t& center, double factor)
  {
    return {center.x + (point.x - center.x) * factor, center.y + (point.y - center.y) * factor};
  }
}

sopin::Triangle::Triangle(const point_t& a, const point_t& b, const point_t& c):
  a_(a),
  b_(b),
  c_(c)
{
  if (getArea() == 0.0)
  {
    throw std::invalid_argument("Triangle vertices must not lie on one line");
  }
}

double sopin::Triangle::getArea() const
{
  const double cross = (b_.x - a_.x) * (c_.y - a_.y) - (c_.x - a_.x) * (b_.y - a_.y);
  return std::fabs(cross) / 2;
}

sopin::rectangle_t sopin::Triangle::getFrameRect() const
{
  const double min_x = std::min({a_.x, b_.x, c_.x});
  const double max_x = std::max({a_.x, b_.x, c_.x});
  const double min_y = std::min({a_.y, b_.y, c_.y});
  const double max_y = std::max({a_.y, b_.y, c_.y});
  return {max_x - min_x, max_y - min_y, {(min_x + max_x) / 2, (min_y + max_y) / 2}};
}

void sopin::Triangle::move(const point_t& pos)
{
  const point_t center = getCenter();
  move(pos.x - center.x, pos.y - center.y);
}

void sopin::Triangle::move(double dx, double dy)
{
  a_ = {a_.x + dx, a_.y + dy};
  b_ = {b_.x + dx, b_.y + dy};
  c_ = {c_.x + dx, c_.y + dy};
}

void sopin::Triangle::scale(double factor)
{
  if (factor <= 0.0)
  {
    throw std::invalid_argument("Scale factor must be positive");
  }
  const point_t center = getCenter();
  a_ = scalePoint(a_, center, factor);
  b_ = scalePoint(b_, center, factor);
  c_ = scalePoint(c_, center, factor);
}

sopin::point_t sopin::Triangle::getCenter() const
{
  return {(a_.x + b_.x + c_.x) / 3, (a_.y + b_.y + c_.y) / 3};
}

sopin::Triangle* sopin::Triangle::clone() const
{
  return new Triangle(*this);
}
