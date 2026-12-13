#include <algorithm>
#include <cstddef>
#include <iostream>
#include <stdexcept>
#include "ellipse.hpp"
#include "rectangle.hpp"
#include "triangle.hpp"

namespace chinikov
{
  rectangle_t getTotalFrameRect(const Shape* const* shapes, std::size_t size)
  {
    if (size == 0)
    {
      return {0.0, 0.0, {0.0, 0.0}};
    }
    rectangle_t first = shapes[0]->getFrameRect();
    double minX = first.pos.x - first.width / 2.0;
    double maxX = first.pos.x + first.width / 2.0;
    double minY = first.pos.y - first.height / 2.0;
    double maxY = first.pos.y + first.height / 2.0;

    for (std::size_t i = 1; i < size; ++i)
    {
      rectangle_t rect = shapes[i]->getFrameRect();
      minX = std::min(minX, rect.pos.x - rect.width / 2.0);
      maxX = std::max(maxX, rect.pos.x + rect.width / 2.0);
      minY = std::min(minY, rect.pos.y - rect.height / 2.0);
      maxY = std::max(maxY, rect.pos.y + rect.height / 2.0);
    }

    return {maxX - minX, maxY - minY, {(minX + maxX) / 2.0, (minY + maxY) / 2.0}};
  }

  void printShapes(std::ostream& out, const Shape* const* shapes, std::size_t size)
  {
    double totalArea = 0.0;
    for (std::size_t i = 0; i < size; ++i)
    {
      double area = shapes[i]->getArea();
      totalArea += area;
      rectangle_t frame = shapes[i]->getFrameRect();
      out << "Shape " << i + 1 << ": area = " << area;
      out << ", frame = (" << frame.width << ", " << frame.height;
      out << ", {" << frame.pos.x << ", " << frame.pos.y << "})\n";
    }
    rectangle_t totalFrame = getTotalFrameRect(shapes, size);
    out << "Total area: " << totalArea << "\n";
    out << "Total frame: (" << totalFrame.width << ", " << totalFrame.height;
    out << ", {" << totalFrame.pos.x << ", " << totalFrame.pos.y << "})\n";
  }

  void scaleShapes(Shape** shapes, std::size_t size, const point_t& center, double factor)
  {
    if (factor <= 0.0)
    {
      throw std::invalid_argument("Invalid scale factor");
    }
    for (std::size_t i = 0; i < size; ++i)
    {
      point_t oldFramePos = shapes[i]->getFrameRect().pos;
      shapes[i]->move(center);
      point_t newFramePos = shapes[i]->getFrameRect().pos;

      double dx = (oldFramePos.x - newFramePos.x) * factor;
      double dy = (oldFramePos.y - newFramePos.y) * factor;

      shapes[i]->scale(factor);
      shapes[i]->move(dx, dy);
    }
  }
}

int main()
{
  try
  {
    chinikov::Rectangle rect({0.0, 0.0}, 5.0, 6.0);
    chinikov::Triangle triang({0.0, 0.0}, {4.0, 6.0}, {10.0, 0.0});
    chinikov::Ellipse ell(10.0, 5.0, {0.0, 0.0});

    constexpr std::size_t shapeSize = 3;
    chinikov::Shape* shapes[shapeSize] = {&rect, &triang, &ell};

    std::cout << "Before scaling:\n";
    chinikov::printShapes(std::cout, shapes, shapeSize);

    double x = 0.0;
    double y = 0.0;
    double factor = 0.0;
    if (!(std::cin >> x >> y >> factor))
    {
      std::cerr << "Invalid input\n";
      return 1;
    }

    chinikov::scaleShapes(shapes, shapeSize, {x, y}, factor);

    std::cout << "After scaling:\n";
    chinikov::printShapes(std::cout, shapes, shapeSize);
  }
  catch (const std::exception& e)
  {
    std::cerr << e.what() << '\n';
    return 1;
  }

  return 0;
}
