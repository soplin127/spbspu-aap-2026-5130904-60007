#include "composite-shape.hpp"
#include <stdexcept>
#include <utility>

namespace tsvetkov
{
  CompositeShape::CompositeShape():
    shapes_{nullptr},
    size_{0}
  {}

  CompositeShape::~CompositeShape()
  {
    clear();
  }

  std::size_t CompositeShape::size() const
  {
    return size_;
  }

  bool CompositeShape::empty() const
  {
    return size_ == 0;
  }

  void CompositeShape::clear()
  {
    for (std::size_t i = 0; i < size_; i++)
    {
      delete shapes_[i];
    }
    delete[] shapes_;
    shapes_ = nullptr;
    size_ = 0;
  }

  void CompositeShape::add(const Shape& shape, std::size_t index)
  {
    if (index > size_)
    {
      throw std::out_of_range("CompositeShape::add: index is out of range");
    }

    Shape** const new_shapes = new Shape*[size_ + 1];
    try
    {
      new_shapes[index] = shape.clone();
    }
    catch (...)
    {
      delete[] new_shapes;
      throw;
    }

    for (std::size_t i = 0; i < index; i++)
    {
      new_shapes[i] = shapes_[i];
    }
    for (std::size_t i = index; i < size_; i++)
    {
      new_shapes[i + 1] = shapes_[i];
    }

    delete[] shapes_;
    shapes_ = new_shapes;
    size_++;
  }

  void CompositeShape::append(const Shape& shape)
  {
    add(shape, size_);
  }

  void CompositeShape::preappend(const Shape& shape)
  {
    add(shape, 0);
  }

  Shape& CompositeShape::at(std::size_t index)
  {
    if (index >= size_)
    {
      throw std::out_of_range("CompositeShape::at: index is out of range");
    }
    return *shapes_[index];
  }

  const Shape& CompositeShape::at(std::size_t index) const
  {
    if (index >= size_)
    {
      throw std::out_of_range("CompositeShape::at: index is out of range");
    }
    return *shapes_[index];
  }

  Shape& CompositeShape::get(std::size_t index)
  {
    return *shapes_[index];
  }

  const Shape& CompositeShape::get(std::size_t index) const
  {
    return *shapes_[index];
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

  CompositeShape::CompositeShape(const CompositeShape& other):
    shapes_{new Shape*[other.size_]},
    size_{other.size_}
  {
    for (std::size_t i = 0; i < size_; i++)
    {
      try
      {
        shapes_[i] = other.shapes_[i]->clone();
      }
      catch (...)
      {
        for (std::size_t j = 0; j < i; j++)
        {
          delete shapes_[j];
        }
        delete[] shapes_;
        throw;
      }
    }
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
    if (this != &other)
    {
      clear();
      shapes_ = other.shapes_;
      size_ = other.size_;
      other.shapes_ = nullptr;
      other.size_ = 0;
    }
    return *this;
  }

  CompositeShape& CompositeShape::operator=(const CompositeShape& other)
  {
    if (this != &other)
    {
      CompositeShape copy(other);
      *this = std::move(copy);
    }
    return *this;
  }

  void CompositeShape::remove(std::size_t index)
  {
    if (index >= size_)
    {
      throw std::out_of_range("CompositeShape::remove: index is out of range");
    }
    delete shapes_[index];
    size_ = size_ - 1;
    for (std::size_t i = index; i < size_; i++)
    {
      shapes_[i] = shapes_[i + 1];
    }
  }

  void CompositeShape::dropFirst()
  {
    remove(0);
  }

  void CompositeShape::dropLast()
  {
    remove(size_ - 1);
  }
}
