#include "rectangle.hpp"

#include <stdexcept>

geometry::Rectangle::Rectangle(double width, double height, const point_t &center):
  rect_{width, height, center}
{
  if ((width <= 0.0) || (height <= 0.0))
  {
    throw std::invalid_argument("Rectangle: width and height must be positive");
  }
}

double geometry::Rectangle::getArea() const
{
  return rect_.width * rect_.height;
}

geometry::rectangle_t geometry::Rectangle::getFrameRect() const
{
  return rect_;
}

void geometry::Rectangle::move(const point_t &p)
{
  rect_.pos = p;
}

void geometry::Rectangle::move(double dx, double dy)
{
  rect_.pos.x += dx;
  rect_.pos.y += dy;
}

void geometry::Rectangle::scale(double k)
{
  if (k <= 0.0)
  {
    throw std::invalid_argument("Rectangle: scale factor must be positive");
  }
  rect_.width *= k;
  rect_.height *= k;
}
