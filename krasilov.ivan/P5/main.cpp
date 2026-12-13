#include <algorithm>
#include <cmath>
#include <cstddef>
#include <iostream>
#include <stdexcept>

#include "shape.hpp"

namespace
{
  const double pi{std::acos(-1.0)};
  const double zero{0.0};
  const double half{0.5};
  const double two{2.0};
  const std::size_t shapes_count{5};

  const double rect_width{4.0};
  const double rect_height{2.0};
  const point_t rect_center{zero, zero};

  const double sq1_side{3.0};
  const point_t sq1_center{5.0, 1.0};

  const double sq2_side{2.0};
  const point_t sq2_corner{-4.0, -3.0};

  const double ring1_outer{3.0};
  const double ring1_inner{1.0};
  const point_t ring1_center{2.0, -5.0};

  const double ring2_outer{2.0};
  const double ring2_inner{1.5};
  const point_t ring2_center{-6.0, 4.0};
}

class Rectangle: public Shape
{
public:
  Rectangle(double width, double height, const point_t& center):
    width_{width},
    height_{height},
    center_{center}
  {
    if (width <= zero || height <= zero)
    {
      throw std::invalid_argument("Rectangle: width and height must be positive");
    }
  }

  double getArea() const override
  {
    return width_ * height_;
  }

  rectangle_t getFrameRect() const override
  {
    return {width_, height_, center_};
  }

  void move(const point_t& p) override
  {
    center_ = p;
  }

  void move(double dx, double dy) override
  {
    center_.x += dx;
    center_.y += dy;
  }

  void scale(double k) override
  {
    if (k <= zero)
    {
      throw std::invalid_argument("Rectangle: scale factor must be positive");
    }
    width_ *= k;
    height_ *= k;
  }

private:
  double width_;
  double height_;
  point_t center_;
};

class Square: public Shape
{
public:
  Square(double side, const point_t& center):
    side_{side},
    center_{center}
  {
    if (side <= zero)
    {
      throw std::invalid_argument("Square: side must be positive");
    }
  }

  static Square fromCorner(double side, const point_t& left_bottom)
  {
    return Square(side, {left_bottom.x + side * half, left_bottom.y + side * half});
  }

  double getArea() const override
  {
    return side_ * side_;
  }

  rectangle_t getFrameRect() const override
  {
    return {side_, side_, center_};
  }

  void move(const point_t& p) override
  {
    center_ = p;
  }

  void move(double dx, double dy) override
  {
    center_.x += dx;
    center_.y += dy;
  }

  void scale(double k) override
  {
    if (k <= zero)
    {
      throw std::invalid_argument("Square: scale factor must be positive");
    }
    side_ *= k;
  }

private:
  double side_;
  point_t center_;
};

class Ring: public Shape
{
public:
  Ring(double outer_radius, double inner_radius, const point_t& center):
    outer_r_{outer_radius},
    inner_r_{inner_radius},
    center_{center}
  {
    if (inner_radius <= zero || outer_radius <= inner_radius)
    {
      throw std::invalid_argument("Ring: need 0 < inner radius < outer radius");
    }
  }

  double getArea() const override
  {
    return pi * (outer_r_ * outer_r_ - inner_r_ * inner_r_);
  }

  rectangle_t getFrameRect() const override
  {
    return {two * outer_r_, two * outer_r_, center_};
  }

  void move(const point_t& p) override
  {
    center_ = p;
  }

  void move(double dx, double dy) override
  {
    center_.x += dx;
    center_.y += dy;
  }

  void scale(double k) override
  {
    if (k <= zero)
    {
      throw std::invalid_argument("Ring: scale factor must be positive");
    }
    outer_r_ *= k;
    inner_r_ *= k;
  }

private:
  double outer_r_;
  double inner_r_;
  point_t center_;
};

void isoScale(Shape* shape, const point_t& p, double k)
{
  if (!shape)
  {
    throw std::invalid_argument("isoScale: null shape");
  }
  if (k <= zero)
  {
    throw std::invalid_argument("isoScale: scale factor must be positive");
  }
  const point_t before{shape->getFrameRect().pos};
  shape->move(p);
  shape->scale(k);
  shape->move((before.x - p.x) * k, (before.y - p.y) * k);
}

rectangle_t totalFrame(Shape* const* shapes, std::size_t n)
{
  if (!shapes || n == 0)
  {
    return {zero, zero, {zero, zero}};
  }

  double left{zero};
  double right{zero};
  double bottom{zero};
  double top{zero};

  for (std::size_t i{0}; i < n; ++i)
  {
    if (!shapes[i])
    {
      continue;
    }
    const rectangle_t r{shapes[i]->getFrameRect()};
    const double l{r.pos.x - r.width * half};
    const double rr{r.pos.x + r.width * half};
    const double b{r.pos.y - r.height * half};
    const double t{r.pos.y + r.height * half};

    if (i == 0)
    {
      left = l;
      right = rr;
      bottom = b;
      top = t;
    }
    else
    {
      left = std::min(left, l);
      right = std::max(right, rr);
      bottom = std::min(bottom, b);
      top = std::max(top, t);
    }
  }

  return {right - left, top - bottom, {(left + right) * half, (bottom + top) * half}};
}

void printFrame(const rectangle_t& r)
{
  std::cout << "width=" << r.width << " height=" << r.height;
  std::cout << " pos=(" << r.pos.x << ", " << r.pos.y << ")\n";
}

void report(Shape* const* shapes, std::size_t n)
{
  double sum{zero};
  for (std::size_t i{0}; i < n; ++i)
  {
    if (!shapes[i])
    {
      continue;
    }
    const double area{shapes[i]->getArea()};
    sum += area;
    std::cout << "Shape " << i + 1 << ": area = " << area << ", frame: ";
    printFrame(shapes[i]->getFrameRect());
  }
  std::cout << "Total area = " << sum << "\n";
  std::cout << "Total frame: ";
  printFrame(totalFrame(shapes, n));
}

void freeShapes(Shape** shapes, std::size_t n)
{
  if (!shapes)
  {
    return;
  }
  for (std::size_t i{0}; i < n; ++i)
  {
    delete shapes[i];
    shapes[i] = nullptr;
  }
}

int main()
{
  Shape* shapes[shapes_count]{};

  try
  {
    shapes[0] = new Rectangle(rect_width, rect_height, rect_center);
    shapes[1] = new Square(sq1_side, sq1_center);
    shapes[2] = new Square(Square::fromCorner(sq2_side, sq2_corner));
    shapes[3] = new Ring(ring1_outer, ring1_inner, ring1_center);
    shapes[4] = new Ring(ring2_outer, ring2_inner, ring2_center);
  }
  catch (const std::exception& e)
  {
    std::cerr << "Cannot create shape: " << e.what() << "\n";
    freeShapes(shapes, shapes_count);
    return 1;
  }

  std::cout << "Before scaling:\n";
  report(shapes, shapes_count);

  point_t p{zero, zero};
  double k{zero};
  if (!(std::cin >> p.x >> p.y >> k))
  {
    std::cerr << "Unexpected input\n";
    freeShapes(shapes, shapes_count);
    return 1;
  }
  if (k <= zero)
  {
    std::cerr << "Scale factor must be positive\n";
    freeShapes(shapes, shapes_count);
    return 1;
  }

  try
  {
    for (std::size_t i{0}; i < shapes_count; ++i)
    {
      isoScale(shapes[i], p, k);
    }
  }
  catch (const std::exception& e)
  {
    std::cerr << "Scaling failed: " << e.what() << "\n";
    freeShapes(shapes, shapes_count);
    return 1;
  }

  std::cout << "After scaling:\n";
  report(shapes, shapes_count);

  freeShapes(shapes, shapes_count);
  return 0;
}
