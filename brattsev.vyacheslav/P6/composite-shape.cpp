#include "composite-shape.hpp"

#include <algorithm>
#include <stdexcept>

namespace
{
  constexpr double TWO = 2.0;
  constexpr std::size_t INITIAL_CAPACITY = 2;
  constexpr std::size_t CAPACITY_MULTIPLIER = 2;
}

geom::CompositeShape::CompositeShape():
  shapes_(nullptr),
  size_(0),
  capacity_(0)
{
}

geom::CompositeShape::CompositeShape(const CompositeShape & other):
  shapes_(nullptr),
  size_(0),
  capacity_(0)
{
  reserve(other.size_);
  for (std::size_t i = 0; i < other.size_; ++i)
  {
    append(other.shapes_[i]->clone());
  }
}

geom::CompositeShape::CompositeShape(CompositeShape && other) noexcept:
  shapes_(other.shapes_),
  size_(other.size_),
  capacity_(other.capacity_)
{
  other.shapes_ = nullptr;
  other.size_ = 0;
  other.capacity_ = 0;
}

geom::CompositeShape & geom::CompositeShape::operator=(const CompositeShape & other)
{
  if (this != &other)
  {
    CompositeShape temp(other);
    swap(temp);
  }
  return *this;
}

geom::CompositeShape & geom::CompositeShape::operator=(CompositeShape && other) noexcept
{
  if (this != &other)
  {
    clear();
    delete[] shapes_;
    shapes_ = other.shapes_;
    size_ = other.size_;
    capacity_ = other.capacity_;
    other.shapes_ = nullptr;
    other.size_ = 0;
    other.capacity_ = 0;
  }
  return *this;
}

geom::CompositeShape::~CompositeShape()
{
  clear();
  delete[] shapes_;
}

geom::Shape * geom::CompositeShape::clone() const
{
  return new CompositeShape(*this);
}

double geom::CompositeShape::getArea() const
{
  double total_area = 0.0;
  for (std::size_t i = 0; i < size_; ++i)
  {
    total_area += shapes_[i]->getArea();
  }
  return total_area;
}

geom::rectangle_t geom::CompositeShape::getFrameRect() const
{
  if (size_ == 0)
  {
    return {0.0, 0.0, {0.0, 0.0}};
  }
  const rectangle_t first_rect = shapes_[0]->getFrameRect();
  double min_x = first_rect.pos.x - first_rect.width / TWO;
  double max_x = first_rect.pos.x + first_rect.width / TWO;
  double min_y = first_rect.pos.y - first_rect.height / TWO;
  double max_y = first_rect.pos.y + first_rect.height / TWO;

  for (std::size_t i = 1; i < size_; ++i)
  {
    const rectangle_t rect = shapes_[i]->getFrameRect();
    min_x = std::min(min_x, rect.pos.x - rect.width / TWO);
    max_x = std::max(max_x, rect.pos.x + rect.width / TWO);
    min_y = std::min(min_y, rect.pos.y - rect.height / TWO);
    max_y = std::max(max_y, rect.pos.y + rect.height / TWO);
  }

  const double width = max_x - min_x;
  const double height = max_y - min_y;
  const point_t center = {(min_x + max_x) / TWO, (min_y + max_y) / TWO};
  return {width, height, center};
}

void geom::CompositeShape::move(const point_t & pos)
{
  if (size_ == 0)
  {
    return;
  }
  const point_t current = getFrameRect().pos;
  move(pos.x - current.x, pos.y - current.y);
}

void geom::CompositeShape::move(double dx, double dy)
{
  for (std::size_t i = 0; i < size_; ++i)
  {
    shapes_[i]->move(dx, dy);
  }
}

void geom::CompositeShape::scale(double factor)
{
  if (factor <= 0.0)
  {
    throw std::invalid_argument("Scale factor must be positive");
  }
  if (size_ == 0)
  {
    return;
  }
  const point_t center = getFrameRect().pos;
  for (std::size_t i = 0; i < size_; ++i)
  {
    const point_t pos_before = shapes_[i]->getFrameRect().pos;
    shapes_[i]->move(center);
    const point_t pos_at_center = shapes_[i]->getFrameRect().pos;
    shapes_[i]->scale(factor);
    const double dx = (pos_before.x - pos_at_center.x) * factor;
    const double dy = (pos_before.y - pos_at_center.y) * factor;
    shapes_[i]->move(dx, dy);
  }
}

void geom::CompositeShape::prepend(Shape * shape)
{
  add(shape, 0);
}

void geom::CompositeShape::append(Shape * shape)
{
  add(shape, size_);
}

void geom::CompositeShape::add(Shape * shape, std::size_t index)
{
  if (shape == nullptr)
  {
    throw std::invalid_argument("Shape pointer is null");
  }
  if (index > size_)
  {
    throw std::out_of_range("Index out of range");
  }
  ensureCapacity(size_ + 1);
  for (std::size_t i = size_; i > index; --i)
  {
    shapes_[i] = shapes_[i - 1];
  }
  shapes_[index] = shape;
  ++size_;
}

geom::Shape * & geom::CompositeShape::first()
{
  return at(0);
}

geom::Shape * const & geom::CompositeShape::first() const
{
  return at(0);
}

geom::Shape * & geom::CompositeShape::last()
{
  if (size_ == 0)
  {
    throw std::out_of_range("CompositeShape is empty");
  }
  return at(size_ - 1);
}

geom::Shape * const & geom::CompositeShape::last() const
{
  if (size_ == 0)
  {
    throw std::out_of_range("CompositeShape is empty");
  }
  return at(size_ - 1);
}

geom::Shape * & geom::CompositeShape::at(std::size_t index)
{
  if (index >= size_)
  {
    throw std::out_of_range("Index out of range");
  }
  return shapes_[index];
}

geom::Shape * const & geom::CompositeShape::at(std::size_t index) const
{
  if (index >= size_)
  {
    throw std::out_of_range("Index out of range");
  }
  return shapes_[index];
}

geom::Shape * & geom::CompositeShape::get(std::size_t index)
{
  return at(index);
}

geom::Shape * const & geom::CompositeShape::get(std::size_t index) const
{
  return at(index);
}

void geom::CompositeShape::remove(std::size_t index)
{
  if (index >= size_)
  {
    throw std::out_of_range("Index out of range");
  }
  delete shapes_[index];
  for (std::size_t i = index; i + 1 < size_; ++i)
  {
    shapes_[i] = shapes_[i + 1];
  }
  --size_;
}

void geom::CompositeShape::dropFirst()
{
  if (size_ > 0)
  {
    remove(0);
  }
}

void geom::CompositeShape::dropLast()
{
  if (size_ > 0)
  {
    remove(size_ - 1);
  }
}

void geom::CompositeShape::clear()
{
  for (std::size_t i = 0; i < size_; ++i)
  {
    delete shapes_[i];
  }
  size_ = 0;
}

std::size_t geom::CompositeShape::size() const
{
  return size_;
}

bool geom::CompositeShape::empty() const
{
  return size_ == 0;
}

void geom::CompositeShape::reserve(std::size_t new_capacity)
{
  if (new_capacity <= capacity_)
  {
    return;
  }
  Shape ** new_shapes = new Shape *[new_capacity];
  for (std::size_t i = 0; i < size_; ++i)
  {
    new_shapes[i] = shapes_[i];
  }
  delete[] shapes_;
  shapes_ = new_shapes;
  capacity_ = new_capacity;
}

void geom::CompositeShape::shrink()
{
  if (capacity_ == size_)
  {
    return;
  }
  if (size_ == 0)
  {
    delete[] shapes_;
    shapes_ = nullptr;
    capacity_ = 0;
    return;
  }
  Shape ** new_shapes = new Shape *[size_];
  for (std::size_t i = 0; i < size_; ++i)
  {
    new_shapes[i] = shapes_[i];
  }
  delete[] shapes_;
  shapes_ = new_shapes;
  capacity_ = size_;
}

std::size_t geom::CompositeShape::capacity() const
{
  return capacity_;
}

void geom::CompositeShape::ensureCapacity(std::size_t needed)
{
  if (needed <= capacity_)
  {
    return;
  }
  std::size_t new_capacity =
      capacity_ == 0 ? INITIAL_CAPACITY : capacity_ * CAPACITY_MULTIPLIER;
  while (new_capacity < needed)
  {
    new_capacity *= CAPACITY_MULTIPLIER;
  }
  reserve(new_capacity);
}

void geom::CompositeShape::swap(CompositeShape & other) noexcept
{
  std::swap(shapes_, other.shapes_);
  std::swap(size_, other.size_);
  std::swap(capacity_, other.capacity_);
}
