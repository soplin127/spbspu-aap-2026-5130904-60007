#include "../common/ring.hpp"

#include <stdexcept>

namespace {
  constexpr double pi = 3.14159265358979323846;
  constexpr double zero = 0.0;
  constexpr double diameter_multiplier = 2.0;
}

Ring::Ring(double outer_radius, double inner_radius, point_t position):
  outer_radius_(outer_radius),
  inner_radius_(inner_radius),
  position_(position)
{
  if (outer_radius <= zero || inner_radius <= zero || inner_radius >= outer_radius) {
    throw std::invalid_argument("Invalid ring radii");
  }
}

double Ring::getArea() const
{
  return pi * (outer_radius_ * outer_radius_ - inner_radius_ * inner_radius_);
}

rectangle_t Ring::getFrameRect() const
{
  return {diameter_multiplier * outer_radius_, diameter_multiplier * outer_radius_, position_};
}

void Ring::move(point_t position)
{
  position_ = position;
}

void Ring::move(double dx, double dy)
{
  position_.x += dx;
  position_.y += dy;
}

void Ring::scale(double factor)
{
  if (factor <= zero) {
    throw std::invalid_argument("Scale factor must be positive");
  }

  outer_radius_ *= factor;
  inner_radius_ *= factor;
}

Shape* Ring::clone() const
{
  return new Ring(*this);
}
