#include "rectangle.hpp"

#include <stdexcept>

namespace
{
  const double zero{0.0};
}

Rectangle::Rectangle(double width, double height, const point_t &center):
  width_{width},
  height_{height},
  center_{center}
{
  if (width <= zero || height <= zero)
  {
    throw std::invalid_argument("Rectangle: width and height must be positive");
  }
}

double Rectangle::getArea() const
{
  return width_ * height_;
}

rectangle_t Rectangle::getFrameRect() const
{
  return {width_, height_, center_};
}

void Rectangle::move(const point_t &p)
{
  center_ = p;
}

void Rectangle::move(double dx, double dy)
{
  center_.x += dx;
  center_.y += dy;
}

void Rectangle::scale(double k)
{
  if (k <= zero)
  {
    throw std::invalid_argument("Rectangle: scale factor must be positive");
  }
  width_ *= k;
  height_ *= k;
}

Rectangle *Rectangle::clone() const
{
  return new Rectangle(*this);
}
