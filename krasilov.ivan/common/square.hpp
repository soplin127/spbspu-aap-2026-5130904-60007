#ifndef SQUARE_HPP
#define SQUARE_HPP

#include "shape.hpp"

class Square: public Shape
{
public:
  Square(double side, const point_t &center);

  static Square fromCorner(double side, const point_t &left_bottom);

  double getArea() const override;
  rectangle_t getFrameRect() const override;
  void move(const point_t &p) override;
  void move(double dx, double dy) override;
  void scale(double k) override;
  Square *clone() const override;

private:
  double side_;
  point_t center_;
};

#endif
