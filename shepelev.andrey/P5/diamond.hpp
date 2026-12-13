#ifndef DIAMOND_HPP
#define DIAMOND_HPP

#include "shape.hpp"

namespace geometry
{
  class Diamond: public Shape
  {
  public:
    Diamond(double diagonal_x, double diagonal_y, const point_t &center);

    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t &p) override;
    void move(double dx, double dy) override;
    void scale(double k) override;

  private:
    rectangle_t frame_;
  };
}

#endif
