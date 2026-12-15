#include "ellipse.hpp"
#include <stdexcept>

namespace volkova
{
  Ellipse::Ellipse(const point_t& center, double radius_x, double radius_y):
    center_(center),
    radius_x_(radius_x),
    radius_y_(radius_y)
  {
    if (radius_x <= 0.0 || radius_y <= 0.0)
    {
      throw std::invalid_argument("Radii must be positive");
    }
  }

  double Ellipse::getArea() const
  {
    const double pi = 3.14159265358979323846;
    return pi * radius_x_ * radius_y_;
  }

  rectangle_t Ellipse::getFrameRect() const
  {
    const double diameter_factor = 2.0;
    return {radius_x_ * diameter_factor, radius_y_ * diameter_factor, center_};
  }

  void Ellipse::move(const point_t& point)
  {
    center_ = point;
  }

  void Ellipse::move(double dx, double dy)
  {
    center_.x += dx;
    center_.y += dy;
  }

  void Ellipse::scale(double coefficient)
  {
    if (coefficient <= 0.0)
    {
      throw std::invalid_argument("Scale coefficient must be positive");
    }
    radius_x_ *= coefficient;
    radius_y_ *= coefficient;
  }

  Shape* Ellipse::clone() const
  {
    return new Ellipse(*this);
  }
}
