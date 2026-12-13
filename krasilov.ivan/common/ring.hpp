#ifndef RING_HPP
#define RING_HPP

#include <shape.hpp>

class Ring: public Shape
{
public:
  Ring(double outer_radius, double inner_radius, const point_t &center);

  double getArea() const override;
  rectangle_t getFrameRect() const override;
  void move(const point_t &p) override;
  void move(double dx, double dy) override;
  void scale(double k) override;
  Ring *clone() const override;

private:
  double outer_r_;
  double inner_r_;
  point_t center_;
};

#endif
