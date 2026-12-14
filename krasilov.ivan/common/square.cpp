#include "square.hpp"

#include <stdexcept>

namespace
{
  const double zero{0.0};
  const double half{0.5};
}

Square::Square(double side, const point_t &center):
  side_{side},
  center_{center}
{
  if (side <= zero)
  {
    throw std::invalid_argument("Square: side must be positive");
  }
}

Square Square::fromCorner(double side, const point_t &left_bottom)
{
  return Square(side, {left_bottom.x + side * half, left_bottom.y + side * half});
}

double Square::getArea() const
{
  return side_ * side_;
}

rectangle_t Square::getFrameRect() const
{
  return {side_, side_, center_};
}

void Square::move(const point_t &p)
{
  center_ = p;
}

void Square::move(double dx, double dy)
{
  center_.x += dx;
  center_.y += dy;
}

void Square::scale(double k)
{
  if (k <= zero)
  {
    throw std::invalid_argument("Square: scale factor must be positive");
  }
  side_ *= k;
}

Square *Square::clone() const
{
  return new Square(*this);
}
