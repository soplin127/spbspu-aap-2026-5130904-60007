#include "square.hpp"

#include <stdexcept>

geom::Square::Square(double side, const point_t & pos):
  side_(side),
  pos_(pos)
{
  if (side <= 0.0)
  {
    throw std::invalid_argument("Square side must be positive");
  }
}

geom::Square::Square(double side, double x, double y):
  side_(side),
  pos_({x, y})
{
  if (side <= 0.0)
  {
    throw std::invalid_argument("Square side must be positive");
  }
}

geom::Shape * geom::Square::clone() const
{
  return new Square(*this);
}

double geom::Square::getArea() const
{
  return side_ * side_;
}

geom::rectangle_t geom::Square::getFrameRect() const
{
  return {side_, side_, pos_};
}

void geom::Square::move(const point_t & pos)
{
  pos_ = pos;
}

void geom::Square::move(double dx, double dy)
{
  pos_.x += dx;
  pos_.y += dy;
}

void geom::Square::scale(double factor)
{
  if (factor <= 0.0)
  {
    throw std::invalid_argument("Scale factor must be positive");
  }
  side_ *= factor;
}
