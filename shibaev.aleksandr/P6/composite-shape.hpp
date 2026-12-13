#ifndef COMPOSITE_SHAPE_HPP
#define COMPOSITE_SHAPE_HPP

#include "../common/shape.hpp"
#include <cstddef>

namespace shibaev {
  class CompositeShape {
  public:
    void preappend(Shape* shape);
    void append(Shape* shape);
    void add(Shape* shape, std::size_t index);
    Shape& last();
    const Shape& last() const;
    Shape& first();
    const Shape& first() const;
    Shape& at(std::size_t index);
    const Shape& at(std::size_t index) const;
    Shape& get(std::size_t index);
    const Shape& get(std::size_t index) const;
    void remove(std::size_t index);
    void dropFirst();
    void dropLast();
    void clear();
    std::size_t size() const;
    bool empty() const;
    CompositeShape();
    ~CompositeShape();
    CompositeShape(const CompositeShape& other);
    CompositeShape& operator=(const CompositeShape& other);
    CompositeShape(CompositeShape&& other) noexcept;
    CompositeShape& operator=(CompositeShape&& other) noexcept;
  private:
    Shape** shapes_;
    std::size_t size_;
  };
}

#endif
