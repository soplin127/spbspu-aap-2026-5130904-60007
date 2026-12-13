#include "ellipse.hpp"
#include <stdexcept>

namespace volkova
{
  Ellipse::Ellipse(const point_t& center, double radiusX, double radiusY):
    center_(center),
    radiusX_(radiusX),
    radiusY_(radiusY)
  {
    if (radiusX <= 0.0 || radiusY <= 0.0)
    {
      throw std::invalid_argument("Radii must be positive");
    }
  }

  double Ellipse::getArea() const
  {
    const double pi = 3.14159265358979323846;
    return pi * radiusX_ * radiusY_;
  }

  rectangle_t Ellipse::getFrameRect() const
  {
    return {radiusX_ * 2.0, radiusY_ * 2.0, center_};
  }

  void Ellipse::move(const point_t& point)
  {
    center_ = point;
  }

  void Ellipse::move(double dx, double dy)
  {
    center_.x += dx;
    center_.y += dy;
  }

  void Ellipse::scale(double coefficient)
  {
    if (coefficient <= 0.0)
    {
      throw std::invalid_argument("Scale coefficient must be positive");
    }
    radiusX_ *= coefficient;
    radiusY_ *= coefficient;
  }

  Shape* Ellipse::clone() const
  {
    return new Ellipse(*this);
  }
}
