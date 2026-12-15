#include "shape.hpp"
#include <stdexcept>

void baskakov::Shape::scale(double k)
{
  if (k <= 0.0) {
    throw std::invalid_argument("Invalid scale factor");
  }
  doScale(k);
}
