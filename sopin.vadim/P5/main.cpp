#include <algorithm>
#include <cmath>
#include <cstddef>
#include <iostream>
#include <stdexcept>
#include "ellipse.hpp"
#include "rectangle.hpp"
#include "triangle.hpp"

namespace sopin
{
  void scaleRelative(Shape& shape, const point_t& origin, double factor)
  {
    const point_t before = shape.getFrameRect().pos;
    shape.move(origin);
    const point_t after = shape.getFrameRect().pos;
    shape.scale(factor);
    shape.move((before.x - after.x) * factor, (before.y - after.y) * factor);
  }

  void scaleAll(Shape* const* shapes, std::size_t count, const point_t& origin, double factor)
  {
    if (factor <= 0.0)
    {
      throw std::invalid_argument("Scale factor must be positive");
    }
    for (std::size_t i = 0; i < count; ++i)
    {
      scaleRelative(*shapes[i], origin, factor);
    }
  }

  rectangle_t getTotalFrame(const Shape* const* shapes, std::size_t count)
  {
    if (count == 0)
    {
      throw std::logic_error("No shapes");
    }
    const rectangle_t first = shapes[0]->getFrameRect();
    double minX = first.pos.x - first.width / 2;
    double maxX = first.pos.x + first.width / 2;
    double minY = first.pos.y - first.height / 2;
    double maxY = first.pos.y + first.height / 2;
    for (std::size_t i = 1; i < count; ++i)
    {
      const rectangle_t frame = shapes[i]->getFrameRect();
      minX = std::min(minX, frame.pos.x - frame.width / 2);
      maxX = std::max(maxX, frame.pos.x + frame.width / 2);
      minY = std::min(minY, frame.pos.y - frame.height / 2);
      maxY = std::max(maxY, frame.pos.y + frame.height / 2);
    }
    return {maxX - minX, maxY - minY, {(minX + maxX) / 2, (minY + maxY) / 2}};
  }

  void printFrame(std::ostream& out, const rectangle_t& frame)
  {
    out << "frame center (" << frame.pos.x << ", " << frame.pos.y << ")";
    out << " width " << frame.width << " height " << frame.height << "\n";
  }

  void printShapes(std::ostream& out, const Shape* const* shapes, std::size_t count)
  {
    double totalArea = 0.0;
    for (std::size_t i = 0; i < count; ++i)
    {
      totalArea += shapes[i]->getArea();
      out << "Shape " << i + 1 << ": area " << shapes[i]->getArea() << ", ";
      printFrame(out, shapes[i]->getFrameRect());
    }
    out << "Total area: " << totalArea << "\n";
    out << "Total ";
    printFrame(out, getTotalFrame(shapes, count));
  }
}

int main()
{
  try
  {
    sopin::Rectangle rectangle({-2, -1}, {2, 3});
    sopin::Triangle triangle({0, 0}, {4, 0}, {0, 3});
    sopin::Ellipse ellipse({4, 4}, 2, 1);

    constexpr std::size_t count = 3;
    sopin::Shape* const shapes[count] = {&rectangle, &triangle, &ellipse};

    std::cout << "Before scaling:\n";
    sopin::printShapes(std::cout, shapes, count);

    sopin::point_t origin = {0.0, 0.0};
    double factor = 0.0;
    if (!(std::cin >> origin.x >> origin.y >> factor))
    {
      std::cerr << "Error: invalid input\n";
      return 1;
    }
    sopin::scaleAll(shapes, count, origin, factor);
    const sopin::rectangle_t total = sopin::getTotalFrame(shapes, count);
    if (!std::isfinite(total.width) || !std::isfinite(total.height))
    {
      std::cerr << "Error: scaling result is out of range\n";
      return 1;
    }

    std::cout << "After scaling:\n";
    sopin::printShapes(std::cout, shapes, count);
  }
  catch (const std::exception& e)
  {
    std::cerr << "Error: " << e.what() << "\n";
    return 1;
  }
  return 0;
}
