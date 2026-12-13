#include "rectangle.hpp"

namespace sapozhkov
{
  Rectangle::Rectangle(point_t lb, point_t rt):
    rect_{rt.x - lb.x, rt.y - lb.y, {(lb.x + rt.x) / 2, (lb.y + rt.y) / 2}}
  {}

  double Rectangle::getArea() const
  {
    return rect_.width * rect_.height;
  }

  rectangle_t Rectangle::getFrameRect() const
  {
    return rect_;
  }

  void Rectangle::move(point_t p)
  {
    rect_.pos = p;
  }

  void Rectangle::move(double dx, double dy)
  {
    rect_.pos = {rect_.pos.x + dx, rect_.pos.y + dy};
  }

  void Rectangle::scale(double k)
  {
    rect_.width = rect_.width * k;
    rect_.height = rect_.height * k;
  }

  Shape* Rectangle::clone() const
  {
    return new Rectangle(*this);
  }
}
