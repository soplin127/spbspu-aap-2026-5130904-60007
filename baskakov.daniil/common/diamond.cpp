#include "diamond.hpp"
#include <stdexcept>

baskakov::Diamond::Diamond(double diag_x, double diag_y, const point_t& pos):
  diag_x_(diag_x),
  diag_y_(diag_y),
  pos_(pos)
{
  if ((diag_x <= 0.0) || (diag_y <= 0.0)) {
    throw std::invalid_argument("Invalid diamond diagonals");
  }
}

double baskakov::Diamond::getArea() const
{
  constexpr double half = 0.5;
  return half * diag_x_ * diag_y_;
}

baskakov::rectangle_t baskakov::Diamond::getFrameRect() const
{
  return {diag_x_, diag_y_, pos_};
}

void baskakov::Diamond::move(const point_t& pos)
{
  pos_ = pos;
}

void baskakov::Diamond::move(double dx, double dy)
{
  pos_.x += dx;
  pos_.y += dy;
}

baskakov::Shape* baskakov::Diamond::clone() const
{
  return new Diamond(*this);
}

void baskakov::Diamond::doScale(double k)
{
  diag_x_ *= k;
  diag_y_ *= k;
}
