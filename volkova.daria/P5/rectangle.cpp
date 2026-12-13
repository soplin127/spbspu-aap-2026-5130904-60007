#include "rectangle.hpp"
#include <stdexcept>

namespace volkova
{
  Rectangle::Rectangle(const point_t& center, double width, double height):
    center_(center),
    width_(width),
    height_(height)
  {
    if (width <= 0.0 || height <= 0.0)
    {
      throw std::invalid_argument("Width and height must be positive");
    }
  }

  double Rectangle::getArea() const
  {
    return width_ * height_;
  }

  rectangle_t Rectangle::getFrameRect() const
  {
    return {width_, height_, center_};
  }

  void Rectangle::move(const point_t& point)
  {
    center_ = point;
  }

  void Rectangle::move(double dx, double dy)
  {
    center_.x += dx;
    center_.y += dy;
  }

  void Rectangle::scale(double coefficient)
  {
    if (coefficient <= 0.0)
    {
      throw std::invalid_argument("Scale coefficient must be positive");
    }
    width_ *= coefficient;
    height_ *= coefficient;
  }
}
