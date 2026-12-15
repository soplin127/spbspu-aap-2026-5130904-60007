#include "ellipse.hpp"
#include <stdexcept>

chinikov::Ellipse::Ellipse(double radius_x, double radius_y, const point_t& pos):
  radius_x_(radius_x),
  radius_y_(radius_y),
  pos_(pos)
{
  if (radius_x_ <= 0.0 || radius_y_ <= 0.0)
  {
    throw std::invalid_argument("Radius must be positive");
  }
}

double chinikov::Ellipse::getArea() const
{
  constexpr double pi = 3.1415926535;
  return pi * radius_x_ * radius_y_;
}

chinikov::rectangle_t chinikov::Ellipse::getFrameRect() const
{
  constexpr double diameter_factor = 2.0;
  return {diameter_factor * radius_x_, diameter_factor * radius_y_, pos_};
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
  radius_x_ *= factor;
  radius_y_ *= factor;
}

chinikov::Shape* chinikov::Ellipse::clone() const
{
  return new Ellipse(*this);
}
