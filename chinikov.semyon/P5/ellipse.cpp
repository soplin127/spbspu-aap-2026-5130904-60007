#include "ellipse.hpp"
#include <stdexcept>

chinikov::Ellipse::Ellipse(double radiusX, double radiusY, const point_t& pos):
  radiusX_(radiusX),
  radiusY_(radiusY),
  pos_(pos)
{
  if (radiusX_ <= 0.0 || radiusY_ <= 0.0)
  {
    throw std::invalid_argument("Radius must be positive");
  }
}

double chinikov::Ellipse::getArea() const
{
  constexpr double pi = 3.1415926535;
  return pi * radiusX_ * radiusY_;
}

chinikov::rectangle_t chinikov::Ellipse::getFrameRect() const
{
  return {2.0 * radiusX_, 2.0 * radiusY_, pos_};
}

void chinikov::Ellipse::move(const point_t& pos)
{
  pos_ = pos;
}

void chinikov::Ellipse::move(double dx, double dy)
{
  pos_.x += dx;
  pos_.y += dy;
}

void chinikov::Ellipse::scale(double factor)
{
  if (factor <= 0.0)
  {
    throw std::invalid_argument("Invalid scale factor");
  }
  radiusX_ *= factor;
  radiusY_ *= factor;
}
