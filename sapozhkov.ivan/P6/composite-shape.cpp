#include "composite-shape.hpp"
#include <stdexcept>
#include <utility>

namespace sapozhkov
{
  CompositeShape::CompositeShape():
    shapes_{nullptr},
    size_{0}
  {}

  size_t CompositeShape::size() const
  {
    return size_;
  }

  bool CompositeShape::empty() const
  {
    return size_ == 0;
  }

  Shape& CompositeShape::get(size_t index)
  {
    return *shapes_[index];
  }

  const Shape& CompositeShape::get(size_t index) const
  {
    return *shapes_[index];
  }

  Shape& CompositeShape::at(size_t index)
  {
    if (index >= size_)
    {
      throw std::out_of_range("index out of range");
    }
    return get(index);
  }

  const Shape& CompositeShape::at(size_t index) const
  {
    if (index >= size_)
    {
      throw std::out_of_range("index out of range");
    }
    return get(index);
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
    return at(size_ - 1);
  }

  const Shape& CompositeShape::last() const
  {
    return at(size_ - 1);
  }

  void CompositeShape::clear()
  {
    for (size_t i = 0; i < size_; ++i)
    {
      delete shapes_[i];
    }
    delete[] shapes_;
    shapes_ = nullptr;
    size_ = 0;
  }

  CompositeShape::~CompositeShape()
  {
    clear();
  }

  void CompositeShape::add(size_t index, Shape* shape)
  {
    if (index > size_)
    {
      delete shape;
      throw std::out_of_range("index out of range");
    }
    Shape** const newShapes = new Shape*[size_ + 1];
    for (size_t i = 0; i < index; ++i)
    {
      newShapes[i] = shapes_[i];
    }
    newShapes[index] = shape;
    for (size_t i = index; i < size_; ++i)
    {
      newShapes[i + 1] = shapes_[i];
    }
    delete[] shapes_;
    shapes_ = newShapes;
    ++size_;
  }

  void CompositeShape::append(Shape* shape)
  {
    add(size_, shape);
  }

  void CompositeShape::preappend(Shape* shape)
  {
    add(0, shape);
  }

  void CompositeShape::remove(size_t index)
  {
    if (index >= size_)
    {
      throw std::out_of_range("index out of range");
    }
    Shape** const newShapes = new Shape*[size_ - 1];
    for (size_t i = 0; i < index; ++i)
    {
      newShapes[i] = shapes_[i];
    }
    for (size_t i = index + 1; i < size_; ++i)
    {
      newShapes[i - 1] = shapes_[i];
    }
    delete shapes_[index];
    delete[] shapes_;
    shapes_ = newShapes;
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

  CompositeShape::CompositeShape(const CompositeShape& other):
    shapes_{new Shape*[other.size_]},
    size_{0}
  {
    try
    {
      for (size_t i = 0; i < other.size_; ++i)
      {
        shapes_[i] = other.shapes_[i]->clone();
        ++size_;
      }
    }
    catch (...)
    {
      clear();
      throw;
    }
  }

  CompositeShape& CompositeShape::operator=(const CompositeShape& other)
  {
    CompositeShape copy(other);
    std::swap(shapes_, copy.shapes_);
    std::swap(size_, copy.size_);
    return *this;
  }

  CompositeShape::CompositeShape(CompositeShape&& other) noexcept:
    shapes_{other.shapes_},
    size_{other.size_}
  {
    other.shapes_ = nullptr;
    other.size_ = 0;
  }

  CompositeShape& CompositeShape::operator=(CompositeShape&& other) noexcept
  {
    std::swap(shapes_, other.shapes_);
    std::swap(size_, other.size_);
    return *this;
  }
}
