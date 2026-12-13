#include "diamond.hpp"

#include <stdexcept>

namespace
{
  constexpr double diagonalsAreaRatio = 0.5;
}

geometry::Diamond::Diamond(double diagonal_x, double diagonal_y, const point_t &center):
  frame_{diagonal_x, diagonal_y, center}
{
  if ((diagonal_x <= 0.0) || (diagonal_y <= 0.0))
  {
    throw std::invalid_argument("Diamond: diagonals must be positive");
  }
}

double geometry::Diamond::getArea() const
{
  return diagonalsAreaRatio * frame_.width * frame_.height;
}

geometry::rectangle_t geometry::Diamond::getFrameRect() const
{
  return frame_;
}

void geometry::Diamond::move(const point_t &p)
{
  frame_.pos = p;
}

void geometry::Diamond::move(double dx, double dy)
{
  frame_.pos.x += dx;
  frame_.pos.y += dy;
}

void geometry::Diamond::scale(double k)
{
  if (k <= 0.0)
  {
    throw std::invalid_argument("Diamond: scale factor must be positive");
  }
  frame_.width *= k;
  frame_.height *= k;
}
