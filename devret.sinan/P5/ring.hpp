#ifndef RING_HPP
#define RING_HPP

#include "base-types.hpp"
#include "shape.hpp"

namespace devret
{
  class Ring: public Shape
  {
  public:
    Ring(const point_t &pos, double outer_radius, double inner_radius);
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t &target) override;
    void move(double delta_x, double delta_y) override;
    void scale(double factor) override;

  private:
    point_t pos_;
    double outer_radius_;
    double inner_radius_;
  };
}

#endif
