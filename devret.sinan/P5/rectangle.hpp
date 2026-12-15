#ifndef RECTANGLE_HPP
#define RECTANGLE_HPP

#include "base-types.hpp"
#include "shape.hpp"

namespace devret
{
  class Rectangle: public Shape
  {
  public:
    Rectangle(const point_t &pos, double width, double height);
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t &target) override;
    void move(double delta_x, double delta_y) override;
    void scale(double factor) override;

  private:
    rectangle_t rect_;
  };
}

#endif
