#ifndef ELLIPSE_HPP
#define ELLIPSE_HPP

#include "shape.hpp"

namespace sopin
{
  class Ellipse: public Shape
  {
  public:
    Ellipse(const point_t& center, double radiusX, double radiusY);
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t& pos) override;
    void move(double dx, double dy) override;
    void scale(double factor) override;
  private:
    point_t center_;
    double radiusX_;
    double radiusY_;
  };
}

#endif
