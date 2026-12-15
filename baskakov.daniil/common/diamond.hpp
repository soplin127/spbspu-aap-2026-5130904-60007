#ifndef DIAMOND_HPP
#define DIAMOND_HPP

#include "base-types.hpp"
#include "shape.hpp"

namespace baskakov {
  struct Diamond final: Shape {
    Diamond(double diag_x, double diag_y, const point_t& pos);

    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t& pos) override;
    void move(double dx, double dy) override;
    Shape* clone() const override;

  private:
    double diag_x_;
    double diag_y_;
    point_t pos_;

    void doScale(double k) override;
  };
}

#endif
