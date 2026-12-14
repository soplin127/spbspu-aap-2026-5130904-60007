#include "composite_shape.hpp"
#include <stdexcept>
#include <utility>

namespace volkova
{
  CompositeShape::CompositeShape():
    shapes_(nullptr),
    size_(0),
    capacity_(0)
  {}

  CompositeShape::CompositeShape(const CompositeShape& other):
    shapes_(nullptr),
    size_(0),
    capacity_(0)
  {
    if (other.size_ > 0)
    {
      shapes_ = new Shape*[other.size_];
      capacity_ = other.size_;
      try
      {
        for (std::size_t i = 0; i < other.size_; ++i)
        {
          shapes_[i] = other.shapes_[i]->clone();
          ++size_;
        }
      }
      catch (...)
      {
        free();
        throw;
      }
    }
  }

  CompositeShape::CompositeShape(CompositeShape&& other) noexcept:
    shapes_(other.shapes_),
    size_(other.size_),
    capacity_(other.capacity_)
  {
    other.shapes_ = nullptr;
    other.size_ = 0;
    other.capacity_ = 0;
  }

  CompositeShape::~CompositeShape()
  {
    free();
  }

  CompositeShape& CompositeShape::operator=(const CompositeShape& other)
  {
    if (this != &other)
    {
      CompositeShape temp(other);
      *this = std::move(temp);
    }
    return *this;
  }

  CompositeShape& CompositeShape::operator=(CompositeShape&& other) noexcept
  {
    if (this != &other)
    {
      free();
      shapes_ = other.shapes_;
      size_ = other.size_;
      capacity_ = other.capacity_;
      other.shapes_ = nullptr;
      other.size_ = 0;
      other.capacity_ = 0;
    }
    return *this;
  }

  double CompositeShape::getArea() const
  {
    double area = 0.0;
    for (std::size_t i = 0; i < size_; ++i)
    {
      area += shapes_[i]->getArea();
    }
    return area;
  }

  rectangle_t CompositeShape::getFrameRect() const
  {
    if (size_ == 0)
    {
      return {0.0, 0.0, {0.0, 0.0}};
    }

    const double half = 2.0;

    rectangle_t frame = shapes_[0]->getFrameRect();
    double min_x = frame.pos.x - frame.width / half;
    double max_x = frame.pos.x + frame.width / half;
    double min_y = frame.pos.y - frame.height / half;
    double max_y = frame.pos.y + frame.height / half;

    for (std::size_t i = 1; i < size_; ++i)
    {
      frame = shapes_[i]->getFrameRect();
      const double left = frame.pos.x - frame.width / half;
      const double right = frame.pos.x + frame.width / half;
      const double bottom = frame.pos.y - frame.height / half;
      const double top = frame.pos.y + frame.height / half;

      if (left < min_x)
      {
        min_x = left;
      }
      if (right > max_x)
      {
        max_x = right;
      }
      if (bottom < min_y)
      {
        min_y = bottom;
      }
      if (top > max_y)
      {
        max_y = top;
      }
    }

    rectangle_t result;
    result.width = max_x - min_x;
    result.height = max_y - min_y;
    result.pos.x = min_x + result.width / half;
    result.pos.y = min_y + result.height / half;
    return result;
  }

  void CompositeShape::move(const point_t& point)
  {
    const rectangle_t frame = getFrameRect();
    const double dx = point.x - frame.pos.x;
    const double dy = point.y - frame.pos.y;
    move(dx, dy);
  }

  void CompositeShape::move(double dx, double dy)
  {
    for (std::size_t i = 0; i < size_; ++i)
    {
      shapes_[i]->move(dx, dy);
    }
  }

  void CompositeShape::scale(double coefficient)
  {
    if (coefficient <= 0.0)
    {
      throw std::invalid_argument("Scale coefficient must be positive");
    }

    const rectangle_t frame = getFrameRect();
    const point_t center = frame.pos;

    for (std::size_t i = 0; i < size_; ++i)
    {
      const point_t shape_center = shapes_[i]->getFrameRect().pos;
      shapes_[i]->move(center);
      shapes_[i]->scale(coefficient);
      const double dx = (shape_center.x - center.x) * coefficient;
      const double dy = (shape_center.y - center.y) * coefficient;
      shapes_[i]->move(dx, dy);
    }
  }

  Shape* CompositeShape::clone() const
  {
    return new CompositeShape(*this);
  }

  void CompositeShape::append(const Shape* shape)
  {
    if (shape == nullptr)
    {
      throw std::invalid_argument("Shape pointer is null");
    }
    if (size_ == capacity_)
    {
      expand();
    }
    shapes_[size_] = shape->clone();
    ++size_;
  }

  void CompositeShape::preappend(const Shape* shape)
  {
    add(0, shape);
  }

  void CompositeShape::add(std::size_t index, const Shape* shape)
  {
    if (shape == nullptr)
    {
      throw std::invalid_argument("Shape pointer is null");
    }
    if (index > size_)
    {
      throw std::out_of_range("Index is out of range");
    }
    if (size_ == capacity_)
    {
      expand();
    }
    for (std::size_t i = size_; i > index; --i)
    {
      shapes_[i] = shapes_[i - 1];
    }
    shapes_[index] = shape->clone();
    ++size_;
  }

  Shape& CompositeShape::last()
  {
    if (size_ == 0)
    {
      throw std::out_of_range("CompositeShape is empty");
    }
    return *shapes_[size_ - 1];
  }

  const Shape& CompositeShape::last() const
  {
    if (size_ == 0)
    {
      throw std::out_of_range("CompositeShape is empty");
    }
    return *shapes_[size_ - 1];
  }

  Shape& CompositeShape::first()
  {
    if (size_ == 0)
    {
      throw std::out_of_range("CompositeShape is empty");
    }
    return *shapes_[0];
  }

  const Shape& CompositeShape::first() const
  {
    if (size_ == 0)
    {
      throw std::out_of_range("CompositeShape is empty");
    }
    return *shapes_[0];
  }

  Shape& CompositeShape::at(std::size_t index)
  {
    if (index >= size_)
    {
      throw std::out_of_range("Index is out of range");
    }
    return *shapes_[index];
  }

  const Shape& CompositeShape::at(std::size_t index) const
  {
    if (index >= size_)
    {
      throw std::out_of_range("Index is out of range");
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

  void CompositeShape::remove(std::size_t index)
  {
    if (index >= size_)
    {
      throw std::out_of_range("Index is out of range");
    }
    delete shapes_[index];
    for (std::size_t i = index; i < size_ - 1; ++i)
    {
      shapes_[i] = shapes_[i + 1];
    }
    --size_;
  }

  void CompositeShape::dropFirst()
  {
    if (size_ == 0)
    {
      return;
    }
    remove(0);
  }

  void CompositeShape::dropLast()
  {
    if (size_ == 0)
    {
      return;
    }
    remove(size_ - 1);
  }

  void CompositeShape::clear()
  {
    free();
    shapes_ = nullptr;
    size_ = 0;
    capacity_ = 0;
  }

  std::size_t CompositeShape::size() const
  {
    return size_;
  }

  bool CompositeShape::empty() const
  {
    return size_ == 0;
  }

  void CompositeShape::expand()
  {
    const std::size_t new_capacity = (capacity_ == 0) ? 2 : capacity_ * 2;
    Shape** const new_shapes = new Shape*[new_capacity];
    for (std::size_t i = 0; i < size_; ++i)
    {
      new_shapes[i] = shapes_[i];
    }
    delete[] shapes_;
    shapes_ = new_shapes;
    capacity_ = new_capacity;
  }

  void CompositeShape::free()
  {
    for (std::size_t i = 0; i < size_; ++i)
    {
      delete shapes_[i];
    }
    delete[] shapes_;
  }
}
