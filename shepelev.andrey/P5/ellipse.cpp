#include "ellipse.hpp"

#include <cmath>
#include <stdexcept>

namespace
{
  const double pi = std::acos(-1.0);
  constexpr double diameterFactor = 2.0;
}

geometry::Ellipse::Ellipse(double radius_x, double radius_y, const point_t &center):
  center_(center),
  radius_x_(radius_x),
  radius_y_(radius_y)
{
  if ((radius_x <= 0.0) || (radius_y <= 0.0))
  {
    throw std::invalid_argument("Ellipse: radii must be positive");
  }
}

double geometry::Ellipse::getArea() const
{
  return pi * radius_x_ * radius_y_;
}

geometry::rectangle_t geometry::Ellipse::getFrameRect() const
{
  return {diameterFactor * radius_x_, diameterFactor * radius_y_, center_};
}

void geometry::Ellipse::move(const point_t &p)
{
  center_ = p;
}

void geometry::Ellipse::move(double dx, double dy)
{
  center_.x += dx;
  center_.y += dy;
}

void geometry::Ellipse::scale(double k)
{
  if (k <= 0.0)
  {
    throw std::invalid_argument("Ellipse: scale factor must be positive");
  }
  radius_x_ *= k;
  radius_y_ *= k;
}
