#include "ring.hpp"
#include <stdexcept>

namespace volkova
{
  Ring::Ring(const point_t& center, double outer_radius, double inner_radius):
    center_(center),
    outer_radius_(outer_radius),
    inner_radius_(inner_radius)
  {
    if (outer_radius <= 0.0 || inner_radius <= 0.0)
    {
      throw std::invalid_argument("Radii must be positive");
    }
    if (inner_radius >= outer_radius)
    {
      throw std::invalid_argument("Inner radius must be less than outer radius");
    }
  }

  double Ring::getArea() const
  {
    const double pi = 3.14159265358979323846;
    return pi * (outer_radius_ * outer_radius_ - inner_radius_ * inner_radius_);
  }

  rectangle_t Ring::getFrameRect() const
  {
    const double diameter_factor = 2.0;
    const double diameter = outer_radius_ * diameter_factor;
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
    outer_radius_ *= coefficient;
    inner_radius_ *= coefficient;
  }

  Shape* Ring::clone() const
  {
    return new Ring(*this);
  }
}
