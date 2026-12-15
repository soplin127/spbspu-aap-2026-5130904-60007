#ifndef COMPOSITE_SHAPE_HPP
#define COMPOSITE_SHAPE_HPP

#include <cstddef>
#include "../common/base-types.hpp"
#include "../common/shape.hpp"

namespace baskakov {
  struct CompositeShape {
    CompositeShape() noexcept;
    CompositeShape(const CompositeShape& other);
    CompositeShape(CompositeShape&& other) noexcept;
    ~CompositeShape();

    CompositeShape& operator=(const CompositeShape& other);
    CompositeShape& operator=(CompositeShape&& other) noexcept;

    void preappend(Shape* shape);
    void preappend(const Shape& shape);
    void append(Shape* shape);
    void append(const Shape& shape);
    void add(std::size_t index, Shape* shape);
    void add(std::size_t index, const Shape& shape);

    Shape& first();
    const Shape& first() const;
    Shape& last();
    const Shape& last() const;
    Shape& at(std::size_t index);
    const Shape& at(std::size_t index) const;
    Shape& get(std::size_t index) noexcept;
    const Shape& get(std::size_t index) const noexcept;

    void remove(std::size_t index);
    void dropFirst();
    void dropLast();
    void clear() noexcept;

    std::size_t size() const noexcept;
    bool empty() const noexcept;
    std::size_t capacity() const noexcept;
    void reserve(std::size_t new_cap);
    void shrink();

    double getArea() const noexcept;
    rectangle_t getFrameRect() const;
    void move(const point_t& pos);
    void move(double dx, double dy);
    void scale(double k);

    void swap(CompositeShape& other) noexcept;

  private:
    Shape** shapes_;
    std::size_t size_;
    std::size_t capacity_;
  };
}

#endif
