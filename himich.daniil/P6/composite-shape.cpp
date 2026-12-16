#include "composite-shape.hpp"
#include <algorithm>
#include <stdexcept>
#include <utility>

himich::CompositeShape::CompositeShape() noexcept:
  items_(nullptr),
  count_(0),
  cap_(0)
{}

himich::CompositeShape::CompositeShape(const CompositeShape& other):
  items_(other.count_ > 0 ? new Shape*[other.count_] : nullptr),
  count_(0),
  cap_(other.count_)
{
  try {
    for (std::size_t i = 0; i < other.count_; ++i) {
      items_[i] = other.items_[i]->clone();
      ++count_;
    }
  } catch (...) {
    clear();
    delete[] items_;
    throw;
  }
}

himich::CompositeShape::CompositeShape(CompositeShape&& other) noexcept:
  items_(other.items_),
  count_(other.count_),
  cap_(other.cap_)
{
  other.items_ = nullptr;
  other.count_ = 0;
  other.cap_ = 0;
}

himich::CompositeShape::~CompositeShape()
{
  clear();
  delete[] items_;
}

himich::CompositeShape& himich::CompositeShape::operator=(const CompositeShape& other)
{
  if (this != &other) {
    CompositeShape temp(other);
    swap(temp);
  }
  return *this;
}

himich::CompositeShape& himich::CompositeShape::operator=(CompositeShape&& other) noexcept
{
  if (this != &other) {
    clear();
    delete[] items_;
    items_ = other.items_;
    count_ = other.count_;
    cap_ = other.cap_;
    other.items_ = nullptr;
    other.count_ = 0;
    other.cap_ = 0;
  }
  return *this;
}

void himich::CompositeShape::preappend(Shape* shape)
{
  add(0, shape);
}

void himich::CompositeShape::preappend(const Shape& shape)
{
  add(0, shape);
}

void himich::CompositeShape::append(Shape* shape)
{
  add(count_, shape);
}

void himich::CompositeShape::append(const Shape& shape)
{
  add(count_, shape);
}

void himich::CompositeShape::add(std::size_t index, Shape* shape)
{
  if (!shape) {
    throw std::invalid_argument("Null shape pointer");
  }
  if (index > count_) {
    throw std::out_of_range("Index out of range");
  }
  if (count_ == cap_) {
    constexpr std::size_t growth_factor = 2;
    reserve(cap_ == 0 ? 1 : cap_ * growth_factor);
  }
  for (std::size_t i = count_; i > index; --i) {
    items_[i] = items_[i - 1];
  }
  items_[index] = shape;
  ++count_;
}

void himich::CompositeShape::add(std::size_t index, const Shape& shape)
{
  if (index > count_) {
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

himich::Shape& himich::CompositeShape::first()
{
  return const_cast< Shape& >(static_cast< const CompositeShape& >(*this).first());
}

const himich::Shape& himich::CompositeShape::first() const
{
  if (empty()) {
    throw std::out_of_range("CompositeShape is empty");
  }
  return *items_[0];
}

himich::Shape& himich::CompositeShape::last()
{
  return const_cast< Shape& >(static_cast< const CompositeShape& >(*this).last());
}

const himich::Shape& himich::CompositeShape::last() const
{
  if (empty()) {
    throw std::out_of_range("CompositeShape is empty");
  }
  return *items_[count_ - 1];
}

himich::Shape& himich::CompositeShape::at(std::size_t index)
{
  return const_cast< Shape& >(static_cast< const CompositeShape& >(*this).at(index));
}

const himich::Shape& himich::CompositeShape::at(std::size_t index) const
{
  if (index >= count_) {
    throw std::out_of_range("Index out of range");
  }
  return *items_[index];
}

himich::Shape& himich::CompositeShape::get(std::size_t index) noexcept
{
  return const_cast< Shape& >(static_cast< const CompositeShape& >(*this).get(index));
}

const himich::Shape& himich::CompositeShape::get(std::size_t index) const noexcept
{
  return *items_[index];
}

void himich::CompositeShape::remove(std::size_t index)
{
  if (index >= count_) {
    throw std::out_of_range("Index out of range");
  }
  delete items_[index];
  for (std::size_t i = index; (i + 1) < count_; ++i) {
    items_[i] = items_[i + 1];
  }
  items_[count_ - 1] = nullptr;
  --count_;
}

void himich::CompositeShape::dropFirst()
{
  if (empty()) {
    throw std::out_of_range("CompositeShape is empty");
  }
  remove(0);
}

void himich::CompositeShape::dropLast()
{
  if (empty()) {
    throw std::out_of_range("CompositeShape is empty");
  }
  remove(count_ - 1);
}

void himich::CompositeShape::clear() noexcept
{
  for (std::size_t i = 0; i < count_; ++i) {
    delete items_[i];
    items_[i] = nullptr;
  }
  count_ = 0;
}

std::size_t himich::CompositeShape::size() const noexcept
{
  return count_;
}

bool himich::CompositeShape::empty() const noexcept
{
  return count_ == 0;
}

std::size_t himich::CompositeShape::capacity() const noexcept
{
  return cap_;
}

void himich::CompositeShape::reserve(std::size_t new_cap)
{
  if (new_cap <= cap_) {
    return;
  }
  Shape** const new_items = new Shape*[new_cap];
  for (std::size_t i = 0; i < count_; ++i) {
    new_items[i] = items_[i];
  }
  delete[] items_;
  items_ = new_items;
  cap_ = new_cap;
}

void himich::CompositeShape::shrink()
{
  if (count_ == cap_) {
    return;
  }
  if (count_ == 0) {
    delete[] items_;
    items_ = nullptr;
    cap_ = 0;
    return;
  }
  Shape** const new_items = new Shape*[count_];
  for (std::size_t i = 0; i < count_; ++i) {
    new_items[i] = items_[i];
  }
  delete[] items_;
  items_ = new_items;
  cap_ = count_;
}

double himich::CompositeShape::getArea() const noexcept
{
  double total_area = 0.0;
  for (std::size_t i = 0; i < count_; ++i) {
    total_area += items_[i]->getArea();
  }
  return total_area;
}

himich::rectangle_t himich::CompositeShape::getFrameRect() const
{
  if (empty()) {
    throw std::logic_error("CompositeShape is empty");
  }
  constexpr double half = 0.5;
  const rectangle_t first_rect = items_[0]->getFrameRect();
  double min_x = first_rect.pos.x - (first_rect.width * half);
  double max_x = first_rect.pos.x + (first_rect.width * half);
  double min_y = first_rect.pos.y - (first_rect.height * half);
  double max_y = first_rect.pos.y + (first_rect.height * half);

  for (std::size_t i = 1; i < count_; ++i) {
    const rectangle_t rect = items_[i]->getFrameRect();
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

void himich::CompositeShape::move(const point_t& pos)
{
  const point_t center = getFrameRect().pos;
  move(pos.x - center.x, pos.y - center.y);
}

void himich::CompositeShape::move(double dx, double dy)
{
  for (std::size_t i = 0; i < count_; ++i) {
    get(i).move(dx, dy);
  }
}

void himich::CompositeShape::scale(double k)
{
  if (k <= 0.0) {
    throw std::invalid_argument("Invalid scale factor");
  }
  const point_t center = getFrameRect().pos;
  for (std::size_t i = 0; i < count_; ++i) {
    const point_t shape_pos = get(i).getFrameRect().pos;
    get(i).move((shape_pos.x - center.x) * (k - 1.0), (shape_pos.y - center.y) * (k - 1.0));
    get(i).scale(k);
  }
}

void himich::CompositeShape::swap(CompositeShape& other) noexcept
{
  std::swap(items_, other.items_);
  std::swap(count_, other.count_);
  std::swap(cap_, other.cap_);
}
