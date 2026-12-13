#ifndef ELLIPSE_HPP
#define ELLIPSE_HPP

#include "shape.hpp"

namespace volkova
{
  class Ellipse: public Shape
  {
  public:
    Ellipse(const point_t& center, double radius_x, double radius_y);

    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t& point) override;
    void move(double dx, double dy) override;
    void scale(double coefficient) override;
    Shape* clone() const override;

  private:
    point_t center_;
    double radius_x_;
    double radius_y_;
  };
}

#endif
