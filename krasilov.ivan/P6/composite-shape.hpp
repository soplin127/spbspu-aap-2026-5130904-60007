#ifndef COMPOSITE_SHAPE_HPP
#define COMPOSITE_SHAPE_HPP

#include <cstddef>
#include "../common/shape.hpp"

class CompositeShape final: public Shape {
public:
  CompositeShape() noexcept = default;
  CompositeShape(const CompositeShape& other);
  CompositeShape(CompositeShape&& other) noexcept;
  CompositeShape& operator=(const CompositeShape& other);
  CompositeShape& operator=(CompositeShape&& other) noexcept;
  ~CompositeShape() override;

  double getArea() const override;
  rectangle_t getFrameRect() const override;
  void move(const point_t& p) override;
  void move(double dx, double dy) override;
  void scale(double k) override;
  CompositeShape* clone() const override;

  void prepend(const Shape& s);
  void append(const Shape& s);
  void add(std::size_t pos, const Shape& s);

  Shape& first();
  const Shape& first() const;
  Shape& last();
  const Shape& last() const;
  Shape& at(std::size_t i);
  const Shape& at(std::size_t i) const;
  Shape& get(std::size_t i) noexcept;
  const Shape& get(std::size_t i) const noexcept;

  void remove(std::size_t i);
  void dropFirst();
  void dropLast();
  void clear() noexcept;

  std::size_t size() const noexcept
  {
    return size_;
  }
  bool empty() const noexcept
  {
    return size_ == 0;
  }
  void reserve(std::size_t n);
  void shrink();
  std::size_t capacity() const noexcept
  {
    return cap_;
  }

private:
  void swap(CompositeShape& other) noexcept;

  Shape** data_ = nullptr;
  std::size_t size_ = 0;
  std::size_t cap_ = 0;
};

void scaleAbout(Shape& shape, const point_t& p, double k);

#endif
