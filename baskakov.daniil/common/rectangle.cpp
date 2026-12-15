#include "rectangle.hpp"
#include <stdexcept>

baskakov::Rectangle::Rectangle(double width, double height, const point_t& pos):
  rect_{width, height, pos}
{
  if ((width <= 0.0) || (height <= 0.0)) {
    throw std::invalid_argument("Invalid rectangle dimensions");
  }
}

double baskakov::Rectangle::getArea() const
{
  return rect_.width * rect_.height;
}

baskakov::rectangle_t baskakov::Rectangle::getFrameRect() const
{
  return rect_;
}

void baskakov::Rectangle::move(const point_t& pos)
{
  rect_.pos = pos;
}

void baskakov::Rectangle::move(double dx, double dy)
{
  rect_.pos.x += dx;
  rect_.pos.y += dy;
}

baskakov::Shape* baskakov::Rectangle::clone() const
{
  return new Rectangle(*this);
}

void baskakov::Rectangle::doScale(double k)
{
  rect_.width *= k;
  rect_.height *= k;
}
