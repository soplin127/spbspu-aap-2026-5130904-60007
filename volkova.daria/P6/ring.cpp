#include "ring.hpp"
#include <stdexcept>

namespace volkova
{
  Ring::Ring(const point_t& center, double outerRadius, double innerRadius):
    center_(center),
    outerRadius_(outerRadius),
    innerRadius_(innerRadius)
  {
    if (outerRadius <= 0.0 || innerRadius <= 0.0)
    {
      throw std::invalid_argument("Radii must be positive");
    }
    if (innerRadius >= outerRadius)
    {
      throw std::invalid_argument("Inner radius must be less than outer radius");
    }
  }

  double Ring::getArea() const
  {
    const double pi = 3.14159265358979323846;
    return pi * (outerRadius_ * outerRadius_ - innerRadius_ * innerRadius_);
  }

  rectangle_t Ring::getFrameRect() const
  {
    const double diameter = outerRadius_ * 2.0;
    return {diameter, diameter, center_};
  }

  void Ring::move(const point_t& point)
  {
    center_ = point;
  }

  void Ring::move(double dx, double dy)
  {
    center_.x += dx;
    center_.y += dy;
  }

  void Ring::scale(double coefficient)
  {
    if (coefficient <= 0.0)
    {
      throw std::invalid_argument("Scale coefficient must be positive");
    }
    outerRadius_ *= coefficient;
    innerRadius_ *= coefficient;
  }

  Shape* Ring::clone() const
  {
    return new Ring(*this);
  }
}
