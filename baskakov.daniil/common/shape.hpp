#ifndef SHAPE_HPP
#define SHAPE_HPP

#include "base-types.hpp"

namespace baskakov {
  struct Shape {
    virtual ~Shape() = default;

    virtual double getArea() const = 0;
    virtual rectangle_t getFrameRect() const = 0;
    virtual void move(const point_t& pos) = 0;
    virtual void move(double dx, double dy) = 0;
    void scale(double k);
    virtual Shape* clone() const = 0;

  protected:
    Shape() = default;
    Shape(const Shape&) = default;
    Shape(Shape&&) = default;
    Shape& operator=(const Shape&) = default;
    Shape& operator=(Shape&&) = default;

  private:
    virtual void doScale(double k) = 0;
  };
}

#endif
