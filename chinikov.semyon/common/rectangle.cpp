#include "rectangle.hpp"
#include <stdexcept>

chinikov::Rectangle::Rectangle(const point_t& pos, double width, double height):
  width_(width),
  height_(height),
  pos_(pos)
{
  if (width_ <= 0.0 || height_ <= 0.0)
  {
    throw std::invalid_argument("Invalid rectangle side");
  }
}

double chinikov::Rectangle::getArea() const
{
  return width_ * height_;
}

chinikov::rectangle_t chinikov::Rectangle::getFrameRect() const
{
  return {width_, height_, pos_};
}

void chinikov::Rectangle::move(const point_t& pos)
{
  pos_ = pos;
}

void chinikov::Rectangle::move(double dx, double dy)
{
  pos_.x += dx;
  pos_.y += dy;
}

void chinikov::Rectangle::scale(double factor)
{
  if (factor <= 0.0)
  {
    throw std::invalid_argument("Invalid scaling");
  }
  width_ *= factor;
  height_ *= factor;
}

chinikov::Shape* chinikov::Rectangle::clone() const
{
  return new Rectangle(*this);
}
