#include "rectangle.hpp"

#include <stdexcept>

namespace devret
{
  Rectangle::Rectangle(const point_t &pos, double width, double height):
    rect_{width, height, pos}
  {
    if (width <= 0 || height <= 0)
    {
      throw std::invalid_argument("rectangle sides must be positive");
    }
  }

  double Rectangle::getArea() const
  {
    return rect_.width * rect_.height;
  }

  rectangle_t Rectangle::getFrameRect() const
  {
    return rect_;
  }

  void Rectangle::move(const point_t &target)
  {
    rect_.pos = target;
  }

  void Rectangle::move(double delta_x, double delta_y)
  {
    rect_.pos.x += delta_x;
    rect_.pos.y += delta_y;
  }

  void Rectangle::scale(double factor)
  {
    if (!(factor > 0))
    {
      throw std::invalid_argument("scale factor must be positive");
    }
    rect_.width *= factor;
    rect_.height *= factor;
  }
}
