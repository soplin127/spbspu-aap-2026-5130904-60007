#ifndef ELLIPSE_HPP
#define ELLIPSE_HPP
#include "shape.hpp"

namespace sapozhkov
{
  class Ellipse: public Shape
  {
  public:
    Ellipse(point_t center, double rx, double ry);
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(point_t p) override;
    void move(double dx, double dy) override;
    void scale(double k) override;
    Shape* clone() const override;
  private:
    double rx_;
    double ry_;
    point_t center_;
  };
}

#endif
