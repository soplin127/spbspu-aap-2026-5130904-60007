#include "composite-shape.hpp"
#include <algorithm>
#include <stdexcept>
#include <utility>

baskakov::CompositeShape::CompositeShape() noexcept:
  shapes_(nullptr),
  size_(0),
  capacity_(0)
{}

baskakov::CompositeShape::CompositeShape(const CompositeShape& other):
  shapes_(other.size_ > 0 ? new Shape*[other.size_] : nullptr),
  size_(0),
  capacity_(other.size_)
{
  try {
    for (std::size_t i = 0; i < other.size_; ++i) {
      shapes_[i] = other.shapes_[i]->clone();
      ++size_;
    }
  } catch (...) {
    clear();
    delete[] shapes_;
    throw;
  }
}

baskakov::CompositeShape::CompositeShape(CompositeShape&& other) noexcept:
  shapes_(other.shapes_),
  size_(other.size_),
  capacity_(other.capacity_)
{
  other.shapes_ = nullptr;
  other.size_ = 0;
  other.capacity_ = 0;
}

baskakov::CompositeShape::~CompositeShape()
{
  clear();
  delete[] shapes_;
}

baskakov::CompositeShape& baskakov::CompositeShape::operator=(const CompositeShape& other)
{
  if (this != &other) {
    CompositeShape temp(other);
    swap(temp);
  }
  return *this;
}

baskakov::CompositeShape& baskakov::CompositeShape::operator=(CompositeShape&& other) noexcept
{
  if (this != &other) {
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

void baskakov::CompositeShape::preappend(Shape* shape)
{
  add(0, shape);
}

void baskakov::CompositeShape::preappend(const Shape& shape)
{
  add(0, shape);
}

void baskakov::CompositeShape::append(Shape* shape)
{
  add(size_, shape);
}

void baskakov::CompositeShape::append(const Shape& shape)
{
  add(size_, shape);
}

void baskakov::CompositeShape::add(std::size_t index, Shape* shape)
{
  if (!shape) {
    throw std::invalid_argument("Null shape pointer");
  }
  if (index > size_) {
    throw std::out_of_range("Index out of range");
  }
  if (size_ == capacity_) {
    constexpr std::size_t growth_factor = 2;
    reserve(capacity_ == 0 ? 1 : capacity_ * growth_factor);
  }
  for (std::size_t i = size_; i > index; --i) {
    shapes_[i] = shapes_[i - 1];
  }
  shapes_[index] = shape;
  ++size_;
}

void baskakov::CompositeShape::add(std::size_t index, const Shape& shape)
{
  if (index > size_) {
    throw std::out_of_range("Index out of range");
  }
  Shape* const copy = shape.clone();
  try {
    add(index, copy);
  } catch (...) {
    delete copy;
    throw;
  }
}

baskakov::Shape& baskakov::CompositeShape::first()
{
  return const_cast< Shape& >(static_cast< const CompositeShape& >(*this).first());
}

const baskakov::Shape& baskakov::CompositeShape::first() const
{
  if (empty()) {
    throw std::out_of_range("CompositeShape is empty");
  }
  return *shapes_[0];
}

baskakov::Shape& baskakov::CompositeShape::last()
{
  return const_cast< Shape& >(static_cast< const CompositeShape& >(*this).last());
}

const baskakov::Shape& baskakov::CompositeShape::last() const
{
  if (empty()) {
    throw std::out_of_range("CompositeShape is empty");
  }
  return *shapes_[size_ - 1];
}

baskakov::Shape& baskakov::CompositeShape::at(std::size_t index)
{
  return const_cast< Shape& >(static_cast< const CompositeShape& >(*this).at(index));
}

const baskakov::Shape& baskakov::CompositeShape::at(std::size_t index) const
{
  if (index >= size_) {
    throw std::out_of_range("Index out of range");
  }
  return *shapes_[index];
}

baskakov::Shape& baskakov::CompositeShape::get(std::size_t index) noexcept
{
  return const_cast< Shape& >(static_cast< const CompositeShape& >(*this).get(index));
}

const baskakov::Shape& baskakov::CompositeShape::get(std::size_t index) const noexcept
{
  return *shapes_[index];
}

void baskakov::CompositeShape::remove(std::size_t index)
{
  if (index >= size_) {
    throw std::out_of_range("Index out of range");
  }
  delete shapes_[index];
  for (std::size_t i = index; (i + 1) < size_; ++i) {
    shapes_[i] = shapes_[i + 1];
  }
  shapes_[size_ - 1] = nullptr;
  --size_;
}

void baskakov::CompositeShape::dropFirst()
{
  if (empty()) {
    throw std::out_of_range("CompositeShape is empty");
  }
  remove(0);
}

void baskakov::CompositeShape::dropLast()
{
  if (empty()) {
    throw std::out_of_range("CompositeShape is empty");
  }
  remove(size_ - 1);
}

void baskakov::CompositeShape::clear() noexcept
{
  for (std::size_t i = 0; i < size_; ++i) {
    delete shapes_[i];
    shapes_[i] = nullptr;
  }
  size_ = 0;
}

std::size_t baskakov::CompositeShape::size() const noexcept
{
  return size_;
}

bool baskakov::CompositeShape::empty() const noexcept
{
  return size_ == 0;
}

std::size_t baskakov::CompositeShape::capacity() const noexcept
{
  return capacity_;
}

void baskakov::CompositeShape::reserve(std::size_t new_cap)
{
  if (new_cap <= capacity_) {
    return;
  }
  Shape** const new_shapes = new Shape*[new_cap];
  for (std::size_t i = 0; i < size_; ++i) {
    new_shapes[i] = shapes_[i];
  }
  delete[] shapes_;
  shapes_ = new_shapes;
  capacity_ = new_cap;
}

void baskakov::CompositeShape::shrink()
{
  if (size_ == capacity_) {
    return;
  }
  if (size_ == 0) {
    delete[] shapes_;
    shapes_ = nullptr;
    capacity_ = 0;
    return;
  }
  Shape** const new_shapes = new Shape*[size_];
  for (std::size_t i = 0; i < size_; ++i) {
    new_shapes[i] = shapes_[i];
  }
  delete[] shapes_;
  shapes_ = new_shapes;
  capacity_ = size_;
}

double baskakov::CompositeShape::getArea() const noexcept
{
  double total_area = 0.0;
  for (std::size_t i = 0; i < size_; ++i) {
    total_area += shapes_[i]->getArea();
  }
  return total_area;
}

baskakov::rectangle_t baskakov::CompositeShape::getFrameRect() const
{
  if (empty()) {
    throw std::logic_error("CompositeShape is empty");
  }
  constexpr double half = 0.5;
  const rectangle_t first_rect = shapes_[0]->getFrameRect();
  double min_x = first_rect.pos.x - (first_rect.width * half);
  double max_x = first_rect.pos.x + (first_rect.width * half);
  double min_y = first_rect.pos.y - (first_rect.height * half);
  double max_y = first_rect.pos.y + (first_rect.height * half);

  for (std::size_t i = 1; i < size_; ++i) {
    const rectangle_t rect = shapes_[i]->getFrameRect();
    const double left = rect.pos.x - (rect.width * half);
    const double right = rect.pos.x + (rect.width * half);
    const double bottom = rect.pos.y - (rect.height * half);
    const double top = rect.pos.y + (rect.height * half);
    min_x = std::min(min_x, left);
    max_x = std::max(max_x, right);
    min_y = std::min(min_y, bottom);
    max_y = std::max(max_y, top);
  }

  return {max_x - min_x, max_y - min_y, {(min_x + max_x) * half, (min_y + max_y) * half}};
}

void baskakov::CompositeShape::move(const point_t& pos)
{
  const point_t center = getFrameRect().pos;
  move(pos.x - center.x, pos.y - center.y);
}

void baskakov::CompositeShape::move(double dx, double dy)
{
  for (std::size_t i = 0; i < size_; ++i) {
    get(i).move(dx, dy);
  }
}

void baskakov::CompositeShape::scale(double k)
{
  if (k <= 0.0) {
    throw std::invalid_argument("Invalid scale factor");
  }
  const point_t center = getFrameRect().pos;
  for (std::size_t i = 0; i < size_; ++i) {
    const point_t shape_pos = get(i).getFrameRect().pos;
    get(i).move((shape_pos.x - center.x) * (k - 1.0), (shape_pos.y - center.y) * (k - 1.0));
    get(i).scale(k);
  }
}

void baskakov::CompositeShape::swap(CompositeShape& other) noexcept
{
  std::swap(shapes_, other.shapes_);
  std::swap(size_, other.size_);
  std::swap(capacity_, other.capacity_);
}
