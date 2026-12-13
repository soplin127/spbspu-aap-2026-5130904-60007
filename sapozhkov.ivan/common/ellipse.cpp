#include "ellipse.hpp"

namespace sapozhkov
{
  Ellipse::Ellipse(point_t center, double rx, double ry):
    rx_{rx},
    ry_{ry},
    center_{center}
  {}

  double Ellipse::getArea() const
  {
    const double pi = 3.14159265358979323846;
    return pi * rx_ * ry_;
  }

  rectangle_t Ellipse::getFrameRect() const
  {
    return {rx_ + rx_, ry_ + ry_, center_};
  }

  void Ellipse::move(point_t p)
  {
    center_ = p;
  }

  void Ellipse::move(double dx, double dy)
  {
    center_ = {center_.x + dx, center_.y + dy};
  }

  void Ellipse::scale(double k)
  {
    rx_ = rx_ * k;
    ry_ = ry_ * k;
  }

  Shape* Ellipse::clone() const
  {
    return new Ellipse(*this);
  }
}
