#include "composite-shape.hpp"
#include <algorithm>
#include <stdexcept>
#include <utility>

chinikov::CompositeShape::CompositeShape():
  size_(0),
  capacity_(0),
  shapes_(nullptr)
{}

chinikov::CompositeShape::CompositeShape(const CompositeShape& other):
  size_(other.size_),
  capacity_(other.size_),
  shapes_(other.size_ > 0 ? new Shape*[other.size_] : nullptr)
{
  std::size_t created = 0;
  try
  {
    for (; created < size_; ++created)
    {
      shapes_[created] = other.shapes_[created]->clone();
    }
  }
  catch (...)
  {
    for (std::size_t i = 0; i < created; ++i)
    {
      delete shapes_[i];
    }
    delete[] shapes_;
    throw;
  }
}

chinikov::CompositeShape::CompositeShape(CompositeShape&& other) noexcept:
  size_(other.size_),
  capacity_(other.capacity_),
  shapes_(other.shapes_)
{
  other.size_ = 0;
  other.capacity_ = 0;
  other.shapes_ = nullptr;
}

chinikov::CompositeShape::~CompositeShape()
{
  clear();
  delete[] shapes_;
}

chinikov::CompositeShape& chinikov::CompositeShape::operator=(const CompositeShape& other)
{
  if (this != &other)
  {
    CompositeShape temp(other);
    swap(temp);
  }
  return *this;
}

chinikov::CompositeShape& chinikov::CompositeShape::operator=(CompositeShape&& other) noexcept
{
  if (this != &other)
  {
    CompositeShape temp(std::move(other));
    swap(temp);
  }
  return *this;
}

void chinikov::CompositeShape::preappend(const Shape* shape)
{
  add(0, shape);
}

void chinikov::CompositeShape::append(const Shape* shape)
{
  add(size_, shape);
}

void chinikov::CompositeShape::add(std::size_t index, const Shape* shape)
{
  if (shape == nullptr)
  {
    throw std::invalid_argument("Shape pointer cannot be null");
  }
  if (index > size_)
  {
    throw std::out_of_range("Index out of range");
  }
  if (size_ == capacity_)
  {
    constexpr std::size_t growth_factor = 2;
    const std::size_t new_capacity = (capacity_ == 0) ? 1 : capacity_ * growth_factor;
    reserve(new_capacity);
  }
  Shape* const cloned = shape->clone();
  for (std::size_t i = size_; i > index; --i)
  {
    shapes_[i] = shapes_[i - 1];
  }
  shapes_[index] = cloned;
  ++size_;
}

chinikov::Shape& chinikov::CompositeShape::first()
{
  return at(0);
}

const chinikov::Shape& chinikov::CompositeShape::first() const
{
  return at(0);
}

chinikov::Shape& chinikov::CompositeShape::last()
{
  return const_cast< Shape& >(static_cast< const CompositeShape& >(*this).last());
}

const chinikov::Shape& chinikov::CompositeShape::last() const
{
  if (empty())
  {
    throw std::out_of_range("CompositeShape is empty");
  }
  return *shapes_[size_ - 1];
}

chinikov::Shape& chinikov::CompositeShape::at(std::size_t index)
{
  return const_cast< Shape& >(static_cast< const CompositeShape& >(*this).at(index));
}

const chinikov::Shape& chinikov::CompositeShape::at(std::size_t index) const
{
  if (index >= size_)
  {
    throw std::out_of_range("Index out of range");
  }
  return *shapes_[index];
}

chinikov::Shape& chinikov::CompositeShape::get(std::size_t index) noexcept
{
  return const_cast< Shape& >(static_cast< const CompositeShape& >(*this).get(index));
}

const chinikov::Shape& chinikov::CompositeShape::get(std::size_t index) const noexcept
{
  return *shapes_[index];
}

void chinikov::CompositeShape::remove(std::size_t index)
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
  shapes_[size_] = nullptr;
}

void chinikov::CompositeShape::dropFirst()
{
  if (empty())
  {
    throw std::out_of_range("CompositeShape is empty");
  }
  remove(0);
}

void chinikov::CompositeShape::dropLast()
{
  if (empty())
  {
    throw std::out_of_range("CompositeShape is empty");
  }
  remove(size_ - 1);
}

void chinikov::CompositeShape::clear() noexcept
{
  for (std::size_t i = 0; i < size_; ++i)
  {
    delete shapes_[i];
    shapes_[i] = nullptr;
  }
  size_ = 0;
}

std::size_t chinikov::CompositeShape::size() const noexcept
{
  return size_;
}

bool chinikov::CompositeShape::empty() const noexcept
{
  return size_ == 0;
}

void chinikov::CompositeShape::reserve(std::size_t new_capacity)
{
  if (new_capacity <= capacity_)
  {
    return;
  }
  Shape** const new_shapes = new Shape*[new_capacity];
  for (std::size_t i = 0; i < size_; ++i)
  {
    new_shapes[i] = shapes_[i];
  }
  delete[] shapes_;
  shapes_ = new_shapes;
  capacity_ = new_capacity;
}

void chinikov::CompositeShape::shrink()
{
  if (size_ == capacity_)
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
  Shape** const new_shapes = new Shape*[size_];
  for (std::size_t i = 0; i < size_; ++i)
  {
    new_shapes[i] = shapes_[i];
  }
  delete[] shapes_;
  shapes_ = new_shapes;
  capacity_ = size_;
}

std::size_t chinikov::CompositeShape::capacity() const noexcept
{
  return capacity_;
}

void chinikov::CompositeShape::swap(CompositeShape& other) noexcept
{
  std::swap(size_, other.size_);
  std::swap(capacity_, other.capacity_);
  std::swap(shapes_, other.shapes_);
}
