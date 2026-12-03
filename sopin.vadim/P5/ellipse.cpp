#include "ellipse.hpp"
#include <stdexcept>

namespace
{
  constexpr double pi = 3.14159265358979323846;
}

sopin::Ellipse::Ellipse(const point_t& center, double radiusX, double radiusY):
  center_(center),
  radiusX_(radiusX),
  radiusY_(radiusY)
{
  if (radiusX <= 0.0 || radiusY <= 0.0)
  {
    throw std::invalid_argument("Ellipse radii must be positive");
  }
}

double sopin::Ellipse::getArea() const
{
  return pi * radiusX_ * radiusY_;
}

sopin::rectangle_t sopin::Ellipse::getFrameRect() const
{
  return {radiusX_ * 2, radiusY_ * 2, center_};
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
  radiusX_ *= factor;
  radiusY_ *= factor;
}
