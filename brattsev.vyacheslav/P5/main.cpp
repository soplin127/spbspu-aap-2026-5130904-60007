#include <algorithm>
#include <cstddef>
#include <iostream>
#include <stdexcept>

#include "base-types.hpp"
#include "circle.hpp"
#include "rectangle.hpp"
#include "shape.hpp"
#include "square.hpp"

namespace geom
{
  void scaleShapes(Shape * const * shapes, std::size_t count, const point_t & center, double factor);
  double getTotalArea(const Shape * const * shapes, std::size_t count);
  rectangle_t getTotalFrameRect(const Shape * const * shapes, std::size_t count);
  void printShapesInfo(std::ostream & out, const Shape * const * shapes, std::size_t count);
  void freeShapes(Shape * const * shapes, std::size_t count);
}

void geom::scaleShapes(Shape * const * shapes, std::size_t count, const point_t & center, double factor)
{
  if (factor <= 0.0)
  {
    throw std::invalid_argument("Invalid scale factor");
  }
  for (std::size_t i = 0; i < count; ++i)
  {
    const point_t pos_before = shapes[i]->getFrameRect().pos;
    shapes[i]->move(center);
    const point_t pos_at_center = shapes[i]->getFrameRect().pos;
    shapes[i]->scale(factor);
    const double dx = (pos_before.x - pos_at_center.x) * factor;
    const double dy = (pos_before.y - pos_at_center.y) * factor;
    shapes[i]->move(dx, dy);
  }
}

double geom::getTotalArea(const Shape * const * shapes, std::size_t count)
{
  double total_area = 0.0;
  for (std::size_t i = 0; i < count; ++i)
  {
    total_area += shapes[i]->getArea();
  }
  return total_area;
}

geom::rectangle_t geom::getTotalFrameRect(const Shape * const * shapes, std::size_t count)
{
  if (count == 0)
  {
    return {0.0, 0.0, {0.0, 0.0}};
  }
  rectangle_t first = shapes[0]->getFrameRect();
  double min_x = first.pos.x - first.width / 2.0;
  double max_x = first.pos.x + first.width / 2.0;
  double min_y = first.pos.y - first.height / 2.0;
  double max_y = first.pos.y + first.height / 2.0;

  for (std::size_t i = 1; i < count; ++i)
  {
    const rectangle_t rect = shapes[i]->getFrameRect();
    min_x = std::min(min_x, rect.pos.x - rect.width / 2.0);
    max_x = std::max(max_x, rect.pos.x + rect.width / 2.0);
    min_y = std::min(min_y, rect.pos.y - rect.height / 2.0);
    max_y = std::max(max_y, rect.pos.y + rect.height / 2.0);
  }

  const double width = max_x - min_x;
  const double height = max_y - min_y;
  const point_t center = {(min_x + max_x) / 2.0, (min_y + max_y) / 2.0};
  return {width, height, center};
}

void geom::printShapesInfo(std::ostream & out, const Shape * const * shapes, std::size_t count)
{
  for (std::size_t i = 0; i < count; ++i)
  {
    const rectangle_t frame = shapes[i]->getFrameRect();
    out << "Shape " << i << ": area = " << shapes[i]->getArea()
        << ", frame = " << frame.width << "x" << frame.height
        << " at (" << frame.pos.x << ", " << frame.pos.y << ")\n";
  }
}

void geom::freeShapes(Shape * const * shapes, std::size_t count)
{
  for (std::size_t i = 0; i < count; ++i)
  {
    delete shapes[i];
  }
}

int main()
{
  geom::Shape * shapes[4] = {nullptr, nullptr, nullptr, nullptr};
  std::size_t count = 0;

  try
  {
    shapes[count++] = new geom::Rectangle(10.0, 4.0, {0.0, 0.0});
    shapes[count++] = new geom::Rectangle({-5.0, -2.0}, {5.0, 2.0});
    shapes[count++] = new geom::Square(6.0, {2.0, 3.0});
    shapes[count++] = new geom::Square(4.0, -3.0, 1.0);
    shapes[count++] = new geom::Circle(5.0, {1.0, -1.0});
    shapes[count++] = new geom::Circle(2.5, 4.0, 4.0);
  }
  catch (const std::exception & e)
  {
    std::cerr << "Initialization error: " << e.what() << "\n";
    geom::freeShapes(shapes, count);
    return 1;
  }

  std::cout << "Before scaling:\n";
  geom::printShapesInfo(std::cout, shapes, count);
  const geom::rectangle_t initial_frame = geom::getTotalFrameRect(shapes, count);
  std::cout << "Total area: " << geom::getTotalArea(shapes, count)
            << ", bounding box: " << initial_frame.width << "x" << initial_frame.height
            << " at (" << initial_frame.pos.x << ", " << initial_frame.pos.y << ")\n";

  geom::point_t center{0.0, 0.0};
  double factor = 0.0;
  std::cout << "Enter scaling center (x y) and factor: ";
  if (!(std::cin >> center.x >> center.y >> factor))
  {
    std::cerr << "Error: invalid input parameters\n";
    geom::freeShapes(shapes, count);
    return 1;
  }

  try
  {
    geom::scaleShapes(shapes, count, center, factor);
  }
  catch (const std::exception & e)
  {
    std::cerr << "Error: " << e.what() << "\n";
    geom::freeShapes(shapes, count);
    return 1;
  }

  std::cout << "\nAfter scaling:\n";
  geom::printShapesInfo(std::cout, shapes, count);
  const geom::rectangle_t final_frame = geom::getTotalFrameRect(shapes, count);
  std::cout << "Total area: " << geom::getTotalArea(shapes, count)
            << ", bounding box: " << final_frame.width << "x" << final_frame.height
            << " at (" << final_frame.pos.x << ", " << final_frame.pos.y << ")\n";

  geom::freeShapes(shapes, count);
  return 0;
}
