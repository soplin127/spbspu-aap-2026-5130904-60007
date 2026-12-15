#include "square.hpp"

#include <stdexcept>

namespace devret
{
  Square::Square(const point_t &pos, double side):
    pos_(pos),
    side_(side)
  {
    if (side <= 0)
    {
      throw std::invalid_argument("square side must be positive");
    }
  }

  double Square::getArea() const
  {
    return side_ * side_;
  }

  rectangle_t Square::getFrameRect() const
  {
    return {side_, side_, pos_};
  }

  void Square::move(const point_t &target)
  {
    pos_ = target;
  }

  void Square::move(double delta_x, double delta_y)
  {
    pos_.x += delta_x;
    pos_.y += delta_y;
  }

  void Square::scale(double factor)
  {
    if (!(factor > 0))
    {
      throw std::invalid_argument("scale factor must be positive");
    }
    side_ *= factor;
  }
}
