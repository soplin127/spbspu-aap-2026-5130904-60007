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
  return 0.5 * std::abs((a_.x - c_.x) * (b_.y - c_.y) - (b_.x - c_.x) * (a_.y - c_.y));
}

chinikov::rectangle_t chinikov::Triangle::getFrameRect() const
{
  double minX = std::min({a_.x, b_.x, c_.x});
  double maxX = std::max({a_.x, b_.x, c_.x});
  double minY = std::min({a_.y, b_.y, c_.y});
  double maxY = std::max({a_.y, b_.y, c_.y});
  double width = maxX - minX;
  double height = maxY - minY;
  point_t center = {(maxX + minX) / 2.0, (maxY + minY) / 2.0};
  return {width, height, center};
}

void chinikov::Triangle::move(const point_t& pos)
{
  point_t center = {(a_.x + b_.x + c_.x) / 3.0, (a_.y + b_.y + c_.y) / 3.0};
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
  point_t center = {(a_.x + b_.x + c_.x) / 3.0, (a_.y + b_.y + c_.y) / 3.0};
  a_.x = center.x + (a_.x - center.x) * factor;
  a_.y = center.y + (a_.y - center.y) * factor;
  b_.x = center.x + (b_.x - center.x) * factor;
  b_.y = center.y + (b_.y - center.y) * factor;
  c_.x = center.x + (c_.x - center.x) * factor;
  c_.y = center.y + (c_.y - center.y) * factor;
}
