#include "ring.hpp"

#include <cmath>
#include <stdexcept>

namespace
{
  const double pi{std::acos(-1.0)};
  const double zero{0.0};
  const double two{2.0};
}

Ring::Ring(double outer_radius, double inner_radius, const point_t &center):
  outer_r_{outer_radius},
  inner_r_{inner_radius},
  center_{center}
{
  if (inner_radius <= zero || outer_radius <= inner_radius)
  {
    throw std::invalid_argument("Ring: need 0 < inner radius < outer radius");
  }
}

double Ring::getArea() const
{
  return pi * (outer_r_ * outer_r_ - inner_r_ * inner_r_);
}

rectangle_t Ring::getFrameRect() const
{
  return {two * outer_r_, two * outer_r_, center_};
}

void Ring::move(const point_t &p)
{
  center_ = p;
}

void Ring::move(double dx, double dy)
{
  center_.x += dx;
  center_.y += dy;
}

void Ring::scale(double k)
{
  if (k <= zero)
  {
    throw std::invalid_argument("Ring: scale factor must be positive");
  }
  outer_r_ *= k;
  inner_r_ *= k;
}

Ring *Ring::clone() const
{
  return new Ring(*this);
}
