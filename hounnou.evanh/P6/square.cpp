#include "../common/square.hpp"

Square::Square(double side, point_t position):
  Rectangle(side, side, position)
{}

Shape* Square::clone() const
{
  return new Square(*this);
}
