#ifndef RECTANGLE_HPP
#define RECTANGLE_HPP
#include "shape.hpp"

namespace sapozhkov
{
  class Rectangle: public Shape
  {
  public:
    Rectangle(point_t leftBottom, point_t rightTop);
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(point_t p) override;
    void move(double dx, double dy) override;
    void scale(double k) override;
  private:
    rectangle_t rect_;
  };
}
#endif
