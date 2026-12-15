#ifndef SQUARE_HPP
#define SQUARE_HPP

#include "shape.hpp"

namespace geom
{
  class Square: public Shape
  {
  public:
    Square(double side, const point_t & pos);
    Square(double side, double x, double y);

    Shape * clone() const override;
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t & pos) override;
    void move(double dx, double dy) override;
    void scale(double factor) override;
  private:
    double side_;
    point_t pos_;
  };
}

#endif
