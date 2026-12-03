#include "rectangle.hpp"
#include <stdexcept>

sopin::Rectangle::Rectangle(const point_t& lowerLeft, const point_t& upperRight):
  width_(upperRight.x - lowerLeft.x),
  height_(upperRight.y - lowerLeft.y),
  center_{(lowerLeft.x + upperRight.x) / 2, (lowerLeft.y + upperRight.y) / 2}
{
  if (width_ <= 0.0 || height_ <= 0.0)
  {
    throw std::invalid_argument("Invalid rectangle corners");
  }
}

double sopin::Rectangle::getArea() const
{
  return width_ * height_;
}

sopin::rectangle_t sopin::Rectangle::getFrameRect() const
{
  return {width_, height_, center_};
}

void sopin::Rectangle::move(const point_t& pos)
{
  center_ = pos;
}

void sopin::Rectangle::move(double dx, double dy)
{
  center_.x += dx;
  center_.y += dy;
}

void sopin::Rectangle::scale(double factor)
{
  if (factor <= 0.0)
  {
    throw std::invalid_argument("Scale factor must be positive");
  }
  width_ *= factor;
  height_ *= factor;
}
