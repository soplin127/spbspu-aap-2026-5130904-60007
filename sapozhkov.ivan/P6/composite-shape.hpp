#ifndef COMPOSITE_SHAPE_HPP
#define COMPOSITE_SHAPE_HPP
#include "../common/shape.hpp"
#include <cstddef>

namespace sapozhkov
{
  class CompositeShape
  {
  public:
    CompositeShape();
    CompositeShape(const CompositeShape& other);
    CompositeShape& operator=(const CompositeShape& other);
    CompositeShape(CompositeShape&& other) noexcept;
    CompositeShape& operator=(CompositeShape&& other) noexcept;
    ~CompositeShape();
    void append(Shape* shape);
    void preappend(Shape* shape);
    void add(size_t index, Shape* shape);
    Shape& first();
    const Shape& first() const;
    Shape& last();
    const Shape& last() const;
    Shape& at(size_t index);
    const Shape& at(size_t index) const;
    Shape& get(size_t index);
    const Shape& get(size_t index) const;
    void remove(size_t index);
    void dropFirst();
    void dropLast();
    void clear();
    size_t size() const;
    bool empty() const;
  private:
    Shape** shapes_;
    size_t size_;
  };
}

#endif
