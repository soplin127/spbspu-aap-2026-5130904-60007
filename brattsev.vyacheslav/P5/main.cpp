#include <algorithm>
#include <cstddef>
#include <iostream>
#include <stdexcept>

#include "../common/base-types.hpp"
#include "../common/circle.hpp"
#include "../common/rectangle.hpp"
#include "../common/shape.hpp"
#include "../common/square.hpp"

namespace
{
  constexpr double TWO = 2.0;
  constexpr double TWO_POINT_FIVE = 2.5;
  constexpr double THREE = 3.0;
  constexpr double FOUR = 4.0;
  constexpr double FIVE = 5.0;
  constexpr double SIX = 6.0;
  constexpr double TEN = 10.0;
  constexpr double NEG_FIVE = -5.0;
  constexpr double NEG_THREE = -3.0;
  constexpr double NEG_TWO = -2.0;
  constexpr double NEG_ONE = -1.0;
  constexpr std::size_t SHAPE_COUNT = 6;
}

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
  const rectangle_t first = shapes[0]->getFrameRect();
  double min_x = first.pos.x - first.width / TWO;
  double max_x = first.pos.x + first.width / TWO;
  double min_y = first.pos.y - first.height / TWO;
  double max_y = first.pos.y + first.height / TWO;

  for (std::size_t i = 1; i < count; ++i)
  {
    const rectangle_t rect = shapes[i]->getFrameRect();
    min_x = std::min(min_x, rect.pos.x - rect.width / TWO);
    max_x = std::max(max_x, rect.pos.x + rect.width / TWO);
    min_y = std::min(min_y, rect.pos.y - rect.height / TWO);
    max_y = std::max(max_y, rect.pos.y + rect.height / TWO);
  }

  const double width = max_x - min_x;
  const double height = max_y - min_y;
  const point_t center = {(min_x + max_x) / TWO, (min_y + max_y) / TWO};
  return {width, height, center};
}

void geom::printShapesInfo(std::ostream & out, const Shape * const * shapes, std::size_t count)
{
  for (std::size_t i = 0; i < count; ++i)
  {
    const rectangle_t frame = shapes[i]->getFrameRect();
    out << "Shape " << i;
    out << ": area = " << shapes[i]->getArea();
    out << ", frame = " << frame.width;
    out << "x" << frame.height;
    out << " at (" << frame.pos.x;
    out << ", " << frame.pos.y << ")\n";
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
  geom::Shape * shapes[SHAPE_COUNT] = {nullptr, nullptr, nullptr, nullptr, nullptr, nullptr};
  std::size_t count = 0;

  try
  {
    shapes[count++] = new geom::Rectangle(TEN, FOUR, {0.0, 0.0});
    shapes[count++] = new geom::Rectangle({NEG_FIVE, NEG_TWO}, {FIVE, TWO});
    shapes[count++] = new geom::Square(SIX, {TWO, THREE});
    shapes[count++] = new geom::Square(FOUR, NEG_THREE, 1.0);
    shapes[count++] = new geom::Circle(FIVE, {1.0, NEG_ONE});
    shapes[count++] = new geom::Circle(TWO_POINT_FIVE, FOUR, FOUR);
  }
  catch (const std::exception & e)
  {
    std::cerr << "Init error: " << e.what() << "\n";
    geom::freeShapes(shapes, count);
    return 1;
  }

  std::cout << "Before scaling:\n";
  geom::printShapesInfo(std::cout, shapes, count);
  const geom::rectangle_t initial_frame = geom::getTotalFrameRect(shapes, count);
  std::cout << "Total area: ";
  std::cout << geom::getTotalArea(shapes, count) << "\n";
  std::cout << "Box: " << initial_frame.width;
  std::cout << "x" << initial_frame.height << "\n";
  std::cout << "Box pos: " << initial_frame.pos.x;
  std::cout << ", " << initial_frame.pos.y << "\n";

  geom::point_t center{0.0, 0.0};
  double factor = 0.0;
  std::cout << "Enter x y factor: ";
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
  std::cout << "Total area: ";
  std::cout << geom::getTotalArea(shapes, count) << "\n";
  std::cout << "Box: " << final_frame.width;
  std::cout << "x" << final_frame.height << "\n";
  std::cout << "Box pos: " << final_frame.pos.x;
  std::cout << ", " << final_frame.pos.y << "\n";

  geom::freeShapes(shapes, count);
  return 0;
}
