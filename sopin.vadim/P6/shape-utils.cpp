#include "shape-utils.hpp"
#include <algorithm>
#include <cmath>
#include <ostream>
#include <stdexcept>

void sopin::scaleRelative(Shape& shape, const point_t& origin, double factor)
{
  if (factor <= 0.0)
  {
    throw std::invalid_argument("Scale factor must be positive");
  }
  const point_t before = shape.getFrameRect().pos;
  shape.move(origin);
  const point_t after = shape.getFrameRect().pos;
  shape.scale(factor);
  shape.move((before.x - after.x) * factor, (before.y - after.y) * factor);
}

sopin::rectangle_t sopin::uniteFrames(const rectangle_t& lhs, const rectangle_t& rhs)
{
  const double min_x = std::min(lhs.pos.x - lhs.width / 2, rhs.pos.x - rhs.width / 2);
  const double max_x = std::max(lhs.pos.x + lhs.width / 2, rhs.pos.x + rhs.width / 2);
  const double min_y = std::min(lhs.pos.y - lhs.height / 2, rhs.pos.y - rhs.height / 2);
  const double max_y = std::max(lhs.pos.y + lhs.height / 2, rhs.pos.y + rhs.height / 2);
  return {max_x - min_x, max_y - min_y, {(min_x + max_x) / 2, (min_y + max_y) / 2}};
}

bool sopin::isFiniteFrame(const rectangle_t& frame)
{
  const bool finite_size = std::isfinite(frame.width) && std::isfinite(frame.height);
  return finite_size && std::isfinite(frame.pos.x) && std::isfinite(frame.pos.y);
}

void sopin::printFrame(std::ostream& out, const rectangle_t& frame)
{
  out << "frame center (" << frame.pos.x << ", " << frame.pos.y << ")";
  out << " width " << frame.width << " height " << frame.height << "\n";
}

void sopin::printShape(std::ostream& out, std::size_t number, const Shape& shape)
{
  out << "Shape " << number << ": area " << shape.getArea() << ", ";
  printFrame(out, shape.getFrameRect());
}
