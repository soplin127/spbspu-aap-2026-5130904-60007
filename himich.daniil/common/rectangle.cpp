#include "rectangle.hpp"
#include <stdexcept>

himich::Rectangle::Rectangle(double width, double height, const point_t& pos):
  rect_{width, height, pos}
{
  if ((width <= 0.0) || (height <= 0.0)) {
    throw std::invalid_argument("Invalid rectangle dimensions");
  }
}

double himich::Rectangle::getArea() const
{
  return rect_.width * rect_.height;
}

himich::rectangle_t himich::Rectangle::getFrameRect() const
{
  return rect_;
}

void himich::Rectangle::move(const point_t& pos)
{
  rect_.pos = pos;
}

void himich::Rectangle::move(double dx, double dy)
{
  rect_.pos.x += dx;
  rect_.pos.y += dy;
}

himich::Shape* himich::Rectangle::clone() const
{
  return new Rectangle(*this);
}

void himich::Rectangle::doScale(double k)
{
  rect_.width *= k;
  rect_.height *= k;
}
