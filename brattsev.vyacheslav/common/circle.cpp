#include "circle.hpp"

#include <stdexcept>

namespace
{
  constexpr double PI = 3.14159265358979323846;
  constexpr double TWO = 2.0;
}

geom::Circle::Circle(double radius, const point_t & pos):
  radius_(radius),
  pos_(pos)
{
  if (radius <= 0.0)
  {
    throw std::invalid_argument("Circle radius must be positive");
  }
}

geom::Circle::Circle(double radius, double x, double y):
  radius_(radius),
  pos_({x, y})
{
  if (radius <= 0.0)
  {
    throw std::invalid_argument("Circle radius must be positive");
  }
}

geom::Shape * geom::Circle::clone() const
{
  return new Circle(*this);
}

double geom::Circle::getArea() const
{
  return PI * radius_ * radius_;
}

geom::rectangle_t geom::Circle::getFrameRect() const
{
  const double diameter = TWO * radius_;
  return {diameter, diameter, pos_};
}

void geom::Circle::move(const point_t & pos)
{
  pos_ = pos;
}

void geom::Circle::move(double dx, double dy)
{
  pos_.x += dx;
  pos_.y += dy;
}

void geom::Circle::scale(double factor)
{
  if (factor <= 0.0)
  {
    throw std::invalid_argument("Scale factor must be positive");
  }
  radius_ *= factor;
}
