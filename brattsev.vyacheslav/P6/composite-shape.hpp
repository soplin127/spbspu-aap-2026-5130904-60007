#ifndef COMPOSITE_SHAPE_HPP
#define COMPOSITE_SHAPE_HPP

#include <cstddef>

#include "../common/shape.hpp"

namespace geom
{
  class CompositeShape: public Shape
  {
  public:
    CompositeShape();
    CompositeShape(const CompositeShape & other);
    CompositeShape(CompositeShape && other) noexcept;
    CompositeShape & operator=(const CompositeShape & other);
    CompositeShape & operator=(CompositeShape && other) noexcept;
    ~CompositeShape() override;

    Shape * clone() const override;
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t & pos) override;
    void move(double dx, double dy) override;
    void scale(double factor) override;

    void prepend(Shape * shape);
    void append(Shape * shape);
    void add(Shape * shape, std::size_t index);

    Shape * & first();
    Shape * const & first() const;
    Shape * & last();
    Shape * const & last() const;

    Shape * & at(std::size_t index);
    Shape * const & at(std::size_t index) const;
    Shape * & get(std::size_t index);
    Shape * const & get(std::size_t index) const;

    void remove(std::size_t index);
    void dropFirst();
    void dropLast();
    void clear();

    std::size_t size() const;
    bool empty() const;

    void reserve(std::size_t new_capacity);
    void shrink();
    std::size_t capacity() const;

  private:
    void ensureCapacity(std::size_t needed);
    void swap(CompositeShape & other) noexcept;

    Shape ** shapes_;
    std::size_t size_;
    std::size_t capacity_;
  };
}

#endif
