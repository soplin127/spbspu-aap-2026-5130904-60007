#include "composite-shape.hpp"

#include <stdexcept>
#include <utility>

namespace shibaev {
  void CompositeShape::preappend(Shape* shape)
  {
    Shape** const temp = new Shape*[size_ + 1];
    temp[0] = shape;
    for (std::size_t i = 1; i < size_ + 1; ++i) {
      temp[i] = shapes_[i - 1];
    }
    delete[] shapes_;
    shapes_ = temp;
    ++size_;
  }

  void CompositeShape::append(Shape* shape)
  {
    Shape** const temp = new Shape*[size_ + 1];
    for (std::size_t i = 0; i < size_; ++i) {
      temp[i] = shapes_[i];
    }
    temp[size_] = shape;
    delete[] shapes_;
    shapes_ = temp;
    ++size_;
  }

  void CompositeShape::add(Shape* shape, std::size_t index)
  {
    if (index > size_) {
      throw std::out_of_range("Index out of range");
    }
    Shape** const temp = new Shape*[size_ + 1];
    temp[index] = shape;
    for (std::size_t i = 0; i < size_ + 1; ++i) {
      if (i < index) {
        temp[i] = shapes_[i];
      } else if (i > index) {
        temp[i] = shapes_[i - 1];
      }
    }
    delete[] shapes_;
    shapes_ = temp;
    ++size_;
  }

  Shape& CompositeShape::last()
  {
    if (size_ == 0) {
      throw std::out_of_range("Composite shape is empty");
    }
    return *shapes_[size_ - 1];
  }

  const Shape& CompositeShape::last() const
  {
    if (size_ == 0) {
      throw std::out_of_range("Composite shape is empty");
    }
    return *shapes_[size_ - 1];
  }

  Shape& CompositeShape::first()
  {
    if (size_ == 0) {
      throw std::out_of_range("Composite shape is empty");
    }
    return *shapes_[0];
  }

  const Shape& CompositeShape::first() const
  {
    if (size_ == 0) {
      throw std::out_of_range("Composite shape is empty");
    }
    return *shapes_[0];
  }

  Shape& CompositeShape::at(std::size_t index)
  {
    if (index >= size_) {
      throw std::out_of_range("Index out of range");
    }
    return *shapes_[index];
  }

  const Shape& CompositeShape::at(std::size_t index) const
  {
    if (index >= size_) {
      throw std::out_of_range("Index out of range");
    }
    return *shapes_[index];
  }

  Shape& CompositeShape::get(std::size_t index)
  {
    if (index >= size_) {
      throw std::out_of_range("Index out of range");
    }
    return *shapes_[index];
  }

  const Shape& CompositeShape::get(std::size_t index) const
  {
    if (index >= size_) {
      throw std::out_of_range("Index out of range");
    }
    return *shapes_[index];
  }

  void CompositeShape::remove(std::size_t index)
  {
    if (index >= size_) {
      throw std::out_of_range("Index out of range");
    }
    Shape** const temp = new Shape*[size_ - 1];
    for (std::size_t i = 0; i < size_ - 1; ++i) {
      if (i < index) {
        temp[i] = shapes_[i];
      } else {
        temp[i] = shapes_[i + 1];
      }
    }
    delete shapes_[index];
    delete[] shapes_;
    shapes_ = temp;
    --size_;
  }

  void CompositeShape::dropFirst()
  {
    remove(0);
  }

  void CompositeShape::dropLast()
  {
    remove(size_ - 1);
  }

  void CompositeShape::clear()
  {
    for (std::size_t i = 0; i < size_; ++i) {
      delete shapes_[i];
    }
    delete[] shapes_;
    shapes_ = nullptr;
    size_ = 0;
  }

  std::size_t CompositeShape::size() const
  {
    return size_;
  }

  bool CompositeShape::empty() const
  {
    return size_ == 0;
  }

  CompositeShape::CompositeShape():
    shapes_(nullptr),
    size_(0)
  {}

  CompositeShape::~CompositeShape()
  {
    clear();
  }

  CompositeShape::CompositeShape(const CompositeShape& other):
    shapes_(nullptr),
    size_(0)
  {
    shapes_ = new Shape*[other.size_];
    try {
      for (std::size_t i = 0; i < other.size_; ++i) {
        shapes_[i] = other.shapes_[i]->clone();
        ++size_;
      }
    } catch (...) {
      clear();
      throw;
    }
  }

  CompositeShape& CompositeShape::operator=(const CompositeShape& other)
  {
    CompositeShape temp(other);
    std::swap(shapes_, temp.shapes_);
    std::swap(size_, temp.size_);
    return *this;
  }

  CompositeShape::CompositeShape(CompositeShape&& other) noexcept
  {
    shapes_ = other.shapes_;
    size_ = other.size_;
    other.shapes_ = nullptr;
    other.size_ = 0;
  }

  CompositeShape& CompositeShape::operator=(CompositeShape&& other) noexcept
  {
    CompositeShape temp(std::move(other));
    std::swap(shapes_, temp.shapes_);
    std::swap(size_, temp.size_);
    return *this;
  }
}
