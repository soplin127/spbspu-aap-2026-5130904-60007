#include "composite-shape.hpp"

#include <algorithm>
#include <memory>
#include <stdexcept>
#include <utility>

namespace {

  void requirePositive(double k)
  {
    if (!(k > 0.0)) {
      throw std::invalid_argument("scale coefficient must be positive");
    }
  }

}

void scaleAbout(Shape& shape, const point_t& p, double k)
{
  requirePositive(k);
  const point_t c = shape.getFrameRect().pos;
  shape.move(p);
  shape.scale(k);
  shape.move(k * (c.x - p.x), k * (c.y - p.y));
}

CompositeShape::CompositeShape(const CompositeShape& other):
  Shape(other)
{
  if (other.size_ == 0) {
    return;
  }
  data_ = new Shape*[other.size_];
  cap_ = other.size_;
  try {
    for (; size_ < other.size_; ++size_) {
      data_[size_] = other.data_[size_]->clone();
    }
  } catch (...) {
    clear();
    delete[] data_;
    data_ = nullptr;
    cap_ = 0;
    throw;
  }
}

CompositeShape::CompositeShape(CompositeShape&& other) noexcept:
  Shape(),
  data_(std::exchange(other.data_, nullptr)),
  size_(std::exchange(other.size_, 0)),
  cap_(std::exchange(other.cap_, 0))
{}

CompositeShape& CompositeShape::operator=(const CompositeShape& other)
{
  CompositeShape tmp(other);
  swap(tmp);
  return *this;
}

CompositeShape& CompositeShape::operator=(CompositeShape&& other) noexcept
{
  if (this != &other) {
    clear();
    delete[] data_;
    data_ = std::exchange(other.data_, nullptr);
    size_ = std::exchange(other.size_, 0);
    cap_ = std::exchange(other.cap_, 0);
  }
  return *this;
}

CompositeShape::~CompositeShape()
{
  clear();
  delete[] data_;
}

void CompositeShape::swap(CompositeShape& other) noexcept
{
  std::swap(data_, other.data_);
  std::swap(size_, other.size_);
  std::swap(cap_, other.cap_);
}

double CompositeShape::getArea() const
{
  double s = 0.0;
  for (std::size_t i = 0; i < size_; ++i) {
    s += data_[i]->getArea();
  }
  return s;
}

rectangle_t CompositeShape::getFrameRect() const
{
  if (size_ == 0) {
    return {0.0, 0.0, {0.0, 0.0}};
  }
  double left = 0, right = 0, bottom = 0, top = 0;
  for (std::size_t i = 0; i < size_; ++i) {
    const rectangle_t f = data_[i]->getFrameRect();
    const double l = f.pos.x - f.width / 2, r = f.pos.x + f.width / 2;
    const double b = f.pos.y - f.height / 2, t = f.pos.y + f.height / 2;
    if (i == 0) {
      left = l;
      right = r;
      bottom = b;
      top = t;
    } else {
      left = std::min(left, l);
      right = std::max(right, r);
      bottom = std::min(bottom, b);
      top = std::max(top, t);
    }
  }
  return {right - left, top - bottom, {(left + right) / 2, (bottom + top) / 2}};
}

void CompositeShape::move(const point_t& p)
{
  const point_t c = getFrameRect().pos;
  move(p.x - c.x, p.y - c.y);
}

void CompositeShape::move(double dx, double dy)
{
  for (std::size_t i = 0; i < size_; ++i) {
    data_[i]->move(dx, dy);
  }
}

void CompositeShape::scale(double k)
{
  requirePositive(k);
  const point_t c = getFrameRect().pos;
  for (std::size_t i = 0; i < size_; ++i) {
    scaleAbout(*data_[i], c, k);
  }
}

CompositeShape* CompositeShape::clone() const
{
  return new CompositeShape(*this);
}

void CompositeShape::add(std::size_t pos, const Shape& s)
{
  if (pos > size_) {
    throw std::out_of_range("CompositeShape::add: bad position");
  }
  std::unique_ptr< Shape > copy(s.clone());
  if (size_ == cap_) {
    reserve(cap_ ? cap_ * 2 : 4);
  }
  std::copy_backward(data_ + pos, data_ + size_, data_ + size_ + 1);
  data_[pos] = copy.release();
  ++size_;
}

void CompositeShape::prepend(const Shape& s)
{
  add(0, s);
}
void CompositeShape::append(const Shape& s)
{
  add(size_, s);
}

Shape& CompositeShape::at(std::size_t i)
{
  if (i >= size_) {
    throw std::out_of_range("CompositeShape::at: index out of range");
  }
  return *data_[i];
}
const Shape& CompositeShape::at(std::size_t i) const
{
  if (i >= size_) {
    throw std::out_of_range("CompositeShape::at: index out of range");
  }
  return *data_[i];
}
Shape& CompositeShape::get(std::size_t i) noexcept
{
  return *data_[i];
}
const Shape& CompositeShape::get(std::size_t i) const noexcept
{
  return *data_[i];
}

Shape& CompositeShape::first()
{
  return at(0);
}
const Shape& CompositeShape::first() const
{
  return at(0);
}
Shape& CompositeShape::last()
{
  if (empty()) {
    throw std::out_of_range("CompositeShape::last: empty");
  }
  return *data_[size_ - 1];
}
const Shape& CompositeShape::last() const
{
  if (empty()) {
    throw std::out_of_range("CompositeShape::last: empty");
  }
  return *data_[size_ - 1];
}

void CompositeShape::remove(std::size_t i)
{
  if (i >= size_) {
    throw std::out_of_range("CompositeShape::remove: index out of range");
  }
  delete data_[i];
  std::copy(data_ + i + 1, data_ + size_, data_ + i);
  --size_;
}

void CompositeShape::dropFirst()
{
  remove(0);
}

void CompositeShape::dropLast()
{
  if (empty()) {
    throw std::out_of_range("CompositeShape::dropLast: empty");
  }
  remove(size_ - 1);
}

void CompositeShape::clear() noexcept
{
  for (std::size_t i = 0; i < size_; ++i) {
    delete data_[i];
  }
  size_ = 0;
}

void CompositeShape::reserve(std::size_t n)
{
  if (n <= cap_) {
    return;
  }
  Shape** const fresh = new Shape*[n];
  std::copy(data_, data_ + size_, fresh);
  delete[] data_;
  data_ = fresh;
  cap_ = n;
}

void CompositeShape::shrink()
{
  if (cap_ == size_) {
    return;
  }
  Shape** const fresh = size_ ? new Shape*[size_] : nullptr;
  std::copy(data_, data_ + size_, fresh);
  delete[] data_;
  data_ = fresh;
  cap_ = size_;
}
