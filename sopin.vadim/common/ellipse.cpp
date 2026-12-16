#include <ellipse.hpp>
#include <stdexcept>

namespace
{
  constexpr double pi = 3.14159265358979323846;
}

sopin::Ellipse::Ellipse(const point_t& center, double radius_x, double radius_y):
  center_(center),
  radius_x_(radius_x),
  radius_y_(radius_y)
{
  if (radius_x <= 0.0 || radius_y <= 0.0)
  {
    throw std::invalid_argument("Ellipse radii must be positive");
  }
}

double sopin::Ellipse::getArea() const
{
  return pi * radius_x_ * radius_y_;
}

sopin::rectangle_t sopin::Ellipse::getFrameRect() const
{
  return {radius_x_ * 2, radius_y_ * 2, center_};
}

void sopin::Ellipse::move(const point_t& pos)
{
  center_ = pos;
}

void sopin::Ellipse::move(double dx, double dy)
{
  center_.x += dx;
  center_.y += dy;
}

void sopin::Ellipse::scale(double factor)
{
  if (factor <= 0.0)
  {
    throw std::invalid_argument("Scale factor must be positive");
  }
  radius_x_ *= factor;
  radius_y_ *= factor;
}

sopin::Ellipse* sopin::Ellipse::clone() const
{
  return new Ellipse(*this);
}
