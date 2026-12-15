#include "ring.hpp"

#include <stdexcept>

namespace devret
{
  const double pi = 3.14159265358979323846;

  Ring::Ring(const point_t &pos, double outer_radius, double inner_radius):
    pos_(pos),
    outer_radius_(outer_radius),
    inner_radius_(inner_radius)
  {
    if (inner_radius <= 0 || outer_radius <= inner_radius)
    {
      throw std::invalid_argument("ring radii must satisfy 0 < inner < outer");
    }
  }

  double Ring::getArea() const
  {
    return pi * (outer_radius_ * outer_radius_ - inner_radius_ * inner_radius_);
  }

  rectangle_t Ring::getFrameRect() const
  {
    const double diameter = 2 * outer_radius_;
    return {diameter, diameter, pos_};
  }

  void Ring::move(const point_t &target)
  {
    pos_ = target;
  }

  void Ring::move(double delta_x, double delta_y)
  {
    pos_.x += delta_x;
    pos_.y += delta_y;
  }

  void Ring::scale(double factor)
  {
    if (!(factor > 0))
    {
      throw std::invalid_argument("scale factor must be positive");
    }
    outer_radius_ *= factor;
    inner_radius_ *= factor;
  }
}
