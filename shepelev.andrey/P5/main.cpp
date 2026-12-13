#include <algorithm>
#include <cstddef>
#include <exception>
#include <iostream>
#include <memory>

#include "diamond.hpp"
#include "ellipse.hpp"
#include "rectangle.hpp"
#include "shape.hpp"

namespace
{
  using ShapePtr = std::unique_ptr< geometry::Shape >;

  constexpr double half = 0.5;
  constexpr int invalidInputCode = 1;
  constexpr int internalErrorCode = 2;

  void scaleAboutPoint(geometry::Shape &shape, const geometry::point_t &point, double factor)
  {
    const geometry::point_t center = shape.getFrameRect().pos;
    shape.scale(factor);
    shape.move(point);
    shape.move(factor * (center.x - point.x), factor * (center.y - point.y));
  }

  void scaleAll(const ShapePtr *shapes, std::size_t count, const geometry::point_t &point, double factor)
  {
    for (std::size_t i = 0; i < count; ++i)
    {
      scaleAboutPoint(*shapes[i], point, factor);
    }
  }

  geometry::rectangle_t getTotalFrame(const ShapePtr *shapes, std::size_t count)
  {
    const geometry::rectangle_t first = shapes[0]->getFrameRect();
    double left = first.pos.x - first.width * half;
    double right = first.pos.x + first.width * half;
    double bottom = first.pos.y - first.height * half;
    double top = first.pos.y + first.height * half;

    for (std::size_t i = 0; i < count; ++i)
    {
      const geometry::rectangle_t frame = shapes[i]->getFrameRect();
      left = std::min(left, frame.pos.x - frame.width * half);
      right = std::max(right, frame.pos.x + frame.width * half);
      bottom = std::min(bottom, frame.pos.y - frame.height * half);
      top = std::max(top, frame.pos.y + frame.height * half);
    }

    const geometry::point_t center = {(left + right) * half, (bottom + top) * half};
    return {right - left, top - bottom, center};
  }

  void printFrame(const geometry::rectangle_t &frame)
  {
    std::cout << "width=" << frame.width << ", height=" << frame.height;
    std::cout << ", center=(" << frame.pos.x << ", " << frame.pos.y << ")\n";
  }

  void printInfo(const ShapePtr *shapes, std::size_t count)
  {
    double total_area = 0.0;
    for (std::size_t i = 0; i < count; ++i)
    {
      const double area = shapes[i]->getArea();
      total_area += area;
      std::cout << "Shape [" << i << "]: area=" << area << "; frame: ";
      printFrame(shapes[i]->getFrameRect());
    }
    std::cout << "Total area: " << total_area << '\n';
    std::cout << "Total frame: ";
    printFrame(getTotalFrame(shapes, count));
  }

  int run(const ShapePtr *shapes, std::size_t count)
  {
    geometry::point_t point = {0.0, 0.0};
    double factor = 0.0;

    std::cout << "Enter scaling point (x y) and scale factor: ";
    if (!(std::cin >> point.x >> point.y >> factor))
    {
      std::cerr << "Error: invalid input\n";
      return invalidInputCode;
    }
    if (!(factor > 0.0))
    {
      std::cerr << "Error: scale factor must be positive\n";
      return invalidInputCode;
    }

    std::cout << "\nBefore scaling:\n";
    printInfo(shapes, count);

    scaleAll(shapes, count, point, factor);

    std::cout << "\nAfter scaling:\n";
    printInfo(shapes, count);
    return 0;
  }
}

int main()
{
  try
  {
    constexpr double rectangleWidth = 4.0;
    constexpr double rectangleHeight = 2.0;
    constexpr geometry::point_t rectangleCenter = {0.0, 0.0};

    constexpr double diamondDiagonalX = 6.0;
    constexpr double diamondDiagonalY = 4.0;
    constexpr geometry::point_t diamondCenter = {5.0, 1.0};

    constexpr double ellipseRadiusX = 3.0;
    constexpr double ellipseRadiusY = 1.5;
    constexpr geometry::point_t ellipseCenter = {-4.0, -2.0};

    constexpr std::size_t count = 3;
    ShapePtr shapes[count];
    shapes[0] = std::make_unique< geometry::Rectangle >(rectangleWidth, rectangleHeight, rectangleCenter);
    shapes[1] = std::make_unique< geometry::Diamond >(diamondDiagonalX, diamondDiagonalY, diamondCenter);
    shapes[2] = std::make_unique< geometry::Ellipse >(ellipseRadiusX, ellipseRadiusY, ellipseCenter);
    return run(shapes, count);
  }
  catch (const std::exception &e)
  {
    std::cerr << "Error: " << e.what() << '\n';
    return internalErrorCode;
  }
}
