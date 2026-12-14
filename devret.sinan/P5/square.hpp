#ifndef SQUARE_HPP
#define SQUARE_HPP

#include "base-types.hpp"
#include "shape.hpp"

namespace devret
{
  class Square: public Shape
  {
  public:
    Square(const point_t &pos, double side);
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t &target) override;
    void move(double delta_x, double delta_y) override;
    void scale(double factor) override;

  private:
    point_t pos_;
    double side_;
  };
}

#endif
