#ifndef SHAPE_HPP
#define SHAPE_HPP

#include "base-types.hpp"

namespace devret
{
  struct Shape
  {
    virtual ~Shape() = default;
    virtual double getArea() const = 0;
    virtual rectangle_t getFrameRect() const = 0;
    virtual void move(const point_t &target) = 0;
    virtual void move(double delta_x, double delta_y) = 0;
    virtual void scale(double factor) = 0;
  };
}

#endif
