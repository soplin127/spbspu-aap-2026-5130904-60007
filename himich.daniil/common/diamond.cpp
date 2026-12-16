#include "diamond.hpp"
#include <stdexcept>

himich::Diamond::Diamond(double diag_x, double diag_y, const point_t& pos):
  diag_x_(diag_x),
  diag_y_(diag_y),
  pos_(pos)
{
  if ((diag_x <= 0.0) || (diag_y <= 0.0)) {
    throw std::invalid_argument("Invalid diamond diagonals");
  }
}

double himich::Diamond::getArea() const
{
  constexpr double half = 0.5;
  return half * diag_x_ * diag_y_;
}

himich::rectangle_t himich::Diamond::getFrameRect() const
{
  return {diag_x_, diag_y_, pos_};
}

void himich::Diamond::move(const point_t& pos)
{
  pos_ = pos;
}

void himich::Diamond::move(double dx, double dy)
{
  pos_.x += dx;
  pos_.y += dy;
}

himich::Shape* himich::Diamond::clone() const
{
  return new Diamond(*this);
}

void himich::Diamond::doScale(double k)
{
  diag_x_ *= k;
  diag_y_ *= k;
}
