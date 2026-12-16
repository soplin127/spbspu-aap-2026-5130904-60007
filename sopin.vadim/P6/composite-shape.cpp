#include "composite-shape.hpp"
#include <stdexcept>
#include <utility>

sopin::CompositeShape::CompositeShape() noexcept:
  shapes_(nullptr),
  size_(0)
{}

sopin::CompositeShape::CompositeShape(const CompositeShape& other):
  shapes_(other.size_ == 0 ? nullptr : new Shape*[other.size_]),
  size_(0)
{
  try
  {
    for (; size_ < other.size_; ++size_)
    {
      shapes_[size_] = other.shapes_[size_]->clone();
    }
  }
  catch (...)
  {
    clear();
    throw;
  }
}

sopin::CompositeShape::CompositeShape(CompositeShape&& other) noexcept:
  shapes_(other.shapes_),
  size_(other.size_)
{
  other.shapes_ = nullptr;
  other.size_ = 0;
}

sopin::CompositeShape::~CompositeShape()
{
  clear();
}

sopin::CompositeShape& sopin::CompositeShape::operator=(const CompositeShape& other)
{
  if (this != &other)
  {
    CompositeShape copy(other);
    swap(copy);
  }
  return *this;
}

sopin::CompositeShape& sopin::CompositeShape::operator=(CompositeShape&& other) noexcept
{
  if (this != &other)
  {
    CompositeShape moved(std::move(other));
    swap(moved);
  }
  return *this;
}

void sopin::CompositeShape::preappend(const Shape& shape)
{
  add(0, shape);
}

void sopin::CompositeShape::append(const Shape& shape)
{
  add(size_, shape);
}

void sopin::CompositeShape::add(std::size_t index, const Shape& shape)
{
  if (index > size_)
  {
    throw std::out_of_range("Insert position is out of range");
  }
  Shape* const added = shape.clone();
  Shape** extended = nullptr;
  try
  {
    extended = new Shape*[size_ + 1];
  }
  catch (...)
  {
    delete added;
    throw;
  }
  for (std::size_t i = 0; i < index; ++i)
  {
    extended[i] = shapes_[i];
  }
  extended[index] = added;
  for (std::size_t i = index; i < size_; ++i)
  {
    extended[i + 1] = shapes_[i];
  }
  delete[] shapes_;
  shapes_ = extended;
  ++size_;
}

sopin::Shape& sopin::CompositeShape::first()
{
  return at(0);
}

const sopin::Shape& sopin::CompositeShape::first() const
{
  return at(0);
}

sopin::Shape& sopin::CompositeShape::last()
{
  return const_cast< Shape& >(static_cast< const CompositeShape& >(*this).last());
}

const sopin::Shape& sopin::CompositeShape::last() const
{
  if (empty())
  {
    throw std::out_of_range("Composite shape is empty");
  }
  return *shapes_[size_ - 1];
}

sopin::Shape& sopin::CompositeShape::at(std::size_t index)
{
  return const_cast< Shape& >(static_cast< const CompositeShape& >(*this).at(index));
}

const sopin::Shape& sopin::CompositeShape::at(std::size_t index) const
{
  if (index >= size_)
  {
    throw std::out_of_range("Shape index is out of range");
  }
  return *shapes_[index];
}

sopin::Shape& sopin::CompositeShape::get(std::size_t index) noexcept
{
  return *shapes_[index];
}

const sopin::Shape& sopin::CompositeShape::get(std::size_t index) const noexcept
{
  return *shapes_[index];
}

void sopin::CompositeShape::remove(std::size_t index)
{
  if (index >= size_)
  {
    throw std::out_of_range("Shape index is out of range");
  }
  const Shape* const removed = shapes_[index];
  for (std::size_t i = index + 1; i < size_; ++i)
  {
    shapes_[i - 1] = shapes_[i];
  }
  --size_;
  delete removed;
}

void sopin::CompositeShape::dropFirst()
{
  remove(0);
}

void sopin::CompositeShape::dropLast()
{
  if (empty())
  {
    throw std::out_of_range("Composite shape is empty");
  }
  remove(size_ - 1);
}

void sopin::CompositeShape::clear() noexcept
{
  for (std::size_t i = 0; i < size_; ++i)
  {
    delete shapes_[i];
  }
  delete[] shapes_;
  shapes_ = nullptr;
  size_ = 0;
}

std::size_t sopin::CompositeShape::size() const noexcept
{
  return size_;
}

bool sopin::CompositeShape::empty() const noexcept
{
  return size_ == 0;
}

void sopin::CompositeShape::swap(CompositeShape& other) noexcept
{
  std::swap(shapes_, other.shapes_);
  std::swap(size_, other.size_);
}
