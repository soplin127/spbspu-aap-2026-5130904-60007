#ifndef RECTANGLE_HPP
#define RECTANGLE_HPP

#include "base-types.hpp"
#include "shape.hpp"

namespace baskakov {
  struct Rectangle final: Shape {
    Rectangle(double width, double height, const point_t& pos);

    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t& pos) override;
    void move(double dx, double dy) override;
    Shape* clone() const override;

  private:
    rectangle_t rect_;

    void doScale(double k) override;
  };
}

#endif
