#include <algorithm>
#include <cstddef>
#include <iostream>
#include <stdexcept>

#include "base-types.hpp"
#include "rectangle.hpp"
#include "ring.hpp"
#include "shape.hpp"
#include "square.hpp"

namespace devret
{
  rectangle_t getTotalFrame(const Shape *const *shapes, size_t count)
  {
    const rectangle_t first = shapes[0]->getFrameRect();
    double left = first.pos.x - first.width / 2;
    double right = first.pos.x + first.width / 2;
    double bottom = first.pos.y - first.height / 2;
    double top = first.pos.y + first.height / 2;
    for (size_t i = 1; i < count; ++i)
    {
      const rectangle_t frame = shapes[i]->getFrameRect();
      left = std::min(left, frame.pos.x - frame.width / 2);
      right = std::max(right, frame.pos.x + frame.width / 2);
      bottom = std::min(bottom, frame.pos.y - frame.height / 2);
      top = std::max(top, frame.pos.y + frame.height / 2);
    }
    return {right - left, top - bottom, {(left + right) / 2, (bottom + top) / 2}};
  }

  void printFrame(const rectangle_t &frame)
  {
    std::cout << "frame: center (" << frame.pos.x << ", " << frame.pos.y << "), ";
    std::cout << "width " << frame.width << ", height " << frame.height << "\n";
  }

  void printShapes(const Shape *const *shapes, size_t count)
  {
    double total_area = 0;
    for (size_t i = 0; i < count; ++i)
    {
      const double area = shapes[i]->getArea();
      total_area += area;
      std::cout << "shape " << i + 1 << ": area " << area << ", ";
      printFrame(shapes[i]->getFrameRect());
    }
    std::cout << "total area: " << total_area << "\n";
    std::cout << "total ";
    printFrame(getTotalFrame(shapes, count));
  }

  void scaleAbout(Shape &shape, const point_t &center, double factor)
  {
    const point_t origin = shape.getFrameRect().pos;
    shape.move(center);
    shape.scale(factor);
    shape.move((origin.x - center.x) * factor, (origin.y - center.y) * factor);
  }

  void scaleAll(Shape *const *shapes, size_t count, const point_t &center, double factor)
  {
    if (!(factor > 0))
    {
      throw std::invalid_argument("scale factor must be positive");
    }
    for (size_t i = 0; i < count; ++i)
    {
      scaleAbout(*shapes[i], center, factor);
    }
  }
}

int main()
{
  const size_t shape_count = 3;
  const devret::point_t rect_pos = {0.0, 0.0};
  const double rect_width = 4.0;
  const double rect_height = 3.0;
  const devret::point_t square_pos = {5.0, 5.0};
  const double square_side = 2.0;
  const devret::point_t ring_pos = {-3.0, 2.0};
  const double ring_outer = 3.0;
  const double ring_inner = 1.0;

  std::cout << "Enter scaling center (x y) and scale factor: ";
  devret::point_t center = {0.0, 0.0};
  double factor = 0.0;
  if (!(std::cin >> center.x >> center.y >> factor))
  {
    std::cerr << "Error: invalid scaling parameters\n";
    return 1;
  }
  if (!(factor > 0))
  {
    std::cerr << "Error: scale factor must be positive\n";
    return 1;
  }

  try
  {
    devret::Rectangle rectangle(rect_pos, rect_width, rect_height);
    devret::Square square(square_pos, square_side);
    devret::Ring ring(ring_pos, ring_outer, ring_inner);
    devret::Shape *const shapes[shape_count] = {&rectangle, &square, &ring};

    std::cout << "Before scaling:\n";
    devret::printShapes(shapes, shape_count);
    devret::scaleAll(shapes, shape_count, center, factor);
    std::cout << "After scaling:\n";
    devret::printShapes(shapes, shape_count);
  }
  catch (const std::exception &error)
  {
    std::cerr << "Error: " << error.what() << "\n";
    return 1;
  }
  return 0;
}
