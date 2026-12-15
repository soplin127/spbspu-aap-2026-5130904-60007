#include <cstddef>
#include <iostream>
#include <stdexcept>

#include "../common/base-types.hpp"
#include "../common/circle.hpp"
#include "../common/rectangle.hpp"
#include "../common/shape.hpp"
#include "../common/square.hpp"
#include "composite-shape.hpp"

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
  constexpr std::size_t SMALL_CAPACITY = 2;
}

namespace geom
{
  void scaleShapes(CompositeShape & composite, const point_t & center, double factor);
  void printCompositeInfo(std::ostream & out, const CompositeShape & composite);
}

void geom::scaleShapes(CompositeShape & composite, const point_t & center, double factor)
{
  if (factor <= 0.0)
  {
    throw std::invalid_argument("Invalid scale factor");
  }
  for (std::size_t i = 0; i < composite.size(); ++i)
  {
    Shape * shape = composite.at(i);
    const point_t pos_before = shape->getFrameRect().pos;
    shape->move(center);
    const point_t pos_at_center = shape->getFrameRect().pos;
    shape->scale(factor);
    const double dx = (pos_before.x - pos_at_center.x) * factor;
    const double dy = (pos_before.y - pos_at_center.y) * factor;
    shape->move(dx, dy);
  }
}

void geom::printCompositeInfo(std::ostream & out, const CompositeShape & composite)
{
  out << "Composite size: " << composite.size();
  out << ", capacity: " << composite.capacity();
  out << ", area: " << composite.getArea() << "\n";
  const rectangle_t frame = composite.getFrameRect();
  out << "Frame: " << frame.width;
  out << "x" << frame.height;
  out << " at (" << frame.pos.x;
  out << ", " << frame.pos.y << ")\n";
}

int main()
{
  geom::CompositeShape composite;
  composite.reserve(SMALL_CAPACITY);

  try
  {
    composite.append(new geom::Rectangle(TEN, FOUR, {0.0, 0.0}));
    composite.append(new geom::Rectangle({NEG_FIVE, NEG_TWO}, {FIVE, TWO}));
    composite.prepend(new geom::Square(SIX, {TWO, THREE}));
    composite.add(new geom::Square(FOUR, NEG_THREE, 1.0), 1);
    composite.append(new geom::Circle(FIVE, {1.0, NEG_ONE}));
    composite.add(new geom::Circle(TWO_POINT_FIVE, FOUR, FOUR), 2);
  }
  catch (const std::exception & e)
  {
    std::cerr << "Init error: " << e.what() << "\n";
    return 1;
  }

  std::cout << "Initial composite:\n";
  geom::printCompositeInfo(std::cout, composite);

  geom::CompositeShape copied(composite);
  geom::CompositeShape moved(static_cast<geom::CompositeShape &&>(copied));
  std::cout << "Moved copy info:\n";
  geom::printCompositeInfo(std::cout, moved);

  composite.dropLast();
  composite.dropFirst();
  std::cout << "After dropFirst/dropLast:\n";
  geom::printCompositeInfo(std::cout, composite);

  composite.shrink();
  std::cout << "After shrink, capacity: " << composite.capacity() << "\n";
  std::cout << "First area: " << composite.first()->getArea() << "\n";
  std::cout << "Last area: " << composite.last()->getArea() << "\n";

  geom::point_t center{0.0, 0.0};
  double factor = 0.0;
  std::cout << "Enter scaling center (x y) and factor: ";
  if (!(std::cin >> center.x >> center.y >> factor))
  {
    std::cerr << "Error: invalid input parameters\n";
    return 1;
  }

  try
  {
    geom::scaleShapes(composite, center, factor);
  }
  catch (const std::exception & e)
  {
    std::cerr << "Error: " << e.what() << "\n";
    return 1;
  }

  std::cout << "\nAfter scaling around point:\n";
  geom::printCompositeInfo(std::cout, composite);

  try
  {
    composite.scale(TWO);
  }
  catch (const std::exception & e)
  {
    std::cerr << "Error: " << e.what() << "\n";
    return 1;
  }
  std::cout << "After composite scale(2):\n";
  geom::printCompositeInfo(std::cout, composite);

  composite.remove(0);
  std::cout << "After remove(0):\n";
  geom::printCompositeInfo(std::cout, composite);

  composite.clear();
  std::cout << "After clear, empty: " << (composite.empty() ? "yes" : "no") << "\n";
  return 0;
}
