#include "rectangle.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

geom::Rectangle::Rectangle(double width, double height, const point_t & pos) :
  width_(width),
  height_(height),
  pos_(pos)
{
  if (width <= 0.0 || height <= 0.0)
  {
    throw std::invalid_argument("Rectangle dimensions must be positive");
  }
}

geom::Rectangle::Rectangle(const point_t & bottomLeft, const point_t & topRight) :
  width_(std::abs(topRight.x - bottomLeft.x)),
  height_(std::abs(topRight.y - bottomLeft.y)),
  pos_({(bottomLeft.x + topRight.x) / 2.0, (bottomLeft.y + topRight.y) / 2.0})
{
  if (width_ <= 0.0 || height_ <= 0.0)
  {
    throw std::invalid_argument("Rectangle points must define non-zero area");
  }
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
