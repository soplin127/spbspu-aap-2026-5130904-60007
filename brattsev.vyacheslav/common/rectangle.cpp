#include "rectangle.hpp"

#include <cmath>
#include <stdexcept>

namespace
{
  constexpr double TWO = 2.0;
}

geom::Rectangle::Rectangle(double width, double height, const point_t & pos):
  width_(width),
  height_(height),
  pos_(pos)
{
  if (width <= 0.0 || height <= 0.0)
  {
    throw std::invalid_argument("Rectangle dimensions must be positive");
  }
}

geom::Rectangle::Rectangle(const point_t & bottom_left, const point_t & top_right):
  width_(std::abs(top_right.x - bottom_left.x)),
  height_(std::abs(top_right.y - bottom_left.y)),
  pos_({(bottom_left.x + top_right.x) / TWO, (bottom_left.y + top_right.y) / TWO})
{
  if (width_ <= 0.0 || height_ <= 0.0)
  {
    throw std::invalid_argument("Rectangle points must define non-zero area");
  }
}

geom::Shape * geom::Rectangle::clone() const
{
  return new Rectangle(*this);
}

double geom::Rectangle::getArea() const
{
  return width_ * height_;
}

geom::rectangle_t geom::Rectangle::getFrameRect() const
{
  return {width_, height_, pos_};
}

void geom::Rectangle::move(const point_t & pos)
{
  pos_ = pos;
}

void geom::Rectangle::move(double dx, double dy)
{
  pos_.x += dx;
  pos_.y += dy;
}

void geom::Rectangle::scale(double factor)
{
  if (factor <= 0.0)
  {
    throw std::invalid_argument("Scale factor must be positive");
  }
  width_ *= factor;
  height_ *= factor;
}
