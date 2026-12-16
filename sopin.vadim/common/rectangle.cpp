#include <rectangle.hpp>
#include <stdexcept>

sopin::Rectangle::Rectangle(const point_t& lower_left, const point_t& upper_right):
  width_(upper_right.x - lower_left.x),
  height_(upper_right.y - lower_left.y),
  center_{(lower_left.x + upper_right.x) / 2, (lower_left.y + upper_right.y) / 2}
{
  if (width_ <= 0.0 || height_ <= 0.0)
  {
    throw std::invalid_argument("Invalid rectangle corners");
  }
}

double sopin::Rectangle::getArea() const
{
  return width_ * height_;
}

sopin::rectangle_t sopin::Rectangle::getFrameRect() const
{
  return {width_, height_, center_};
}

void sopin::Rectangle::move(const point_t& pos)
{
  center_ = pos;
}

void sopin::Rectangle::move(double dx, double dy)
{
  center_.x += dx;
  center_.y += dy;
}

void sopin::Rectangle::scale(double factor)
{
  if (factor <= 0.0)
  {
    throw std::invalid_argument("Scale factor must be positive");
  }
  width_ *= factor;
  height_ *= factor;
}

sopin::Rectangle* sopin::Rectangle::clone() const
{
  return new Rectangle(*this);
}
