#include <cstddef>
#include <iostream>
#include <stdexcept>
#include "../common/ellipse.hpp"
#include "../common/rectangle.hpp"
#include "shape-utils.hpp"
#include "../common/triangle.hpp"
#include "composite-shape.hpp"

namespace sopin
{
  void scaleAll(CompositeShape& shapes, const point_t& origin, double factor)
  {
    if (factor <= 0.0)
    {
      throw std::invalid_argument("Scale factor must be positive");
    }
    for (std::size_t i = 0; i < shapes.size(); ++i)
    {
      scaleRelative(shapes.get(i), origin, factor);
    }
  }

  rectangle_t getTotalFrame(const CompositeShape& shapes)
  {
    rectangle_t total = shapes.first().getFrameRect();
    for (std::size_t i = 1; i < shapes.size(); ++i)
    {
      total = uniteFrames(total, shapes.get(i).getFrameRect());
    }
    return total;
  }

  void printShapes(std::ostream& out, const CompositeShape& shapes)
  {
    double total_area = 0.0;
    for (std::size_t i = 0; i < shapes.size(); ++i)
    {
      total_area += shapes.get(i).getArea();
      printShape(out, i + 1, shapes.get(i));
    }
    out << "Total area: " << total_area << "\n";
    out << "Total ";
    printFrame(out, getTotalFrame(shapes));
  }
}

int main()
{
  try
  {
    sopin::CompositeShape shapes;
    shapes.append(sopin::Rectangle({-2, -1}, {2, 3}));
    shapes.append(sopin::Ellipse({4, 4}, 2, 1));
    shapes.preappend(sopin::Triangle({0, 0}, {4, 0}, {0, 3}));
    shapes.add(2, sopin::Rectangle({1, -3}, {3, -2}));

    std::cout << "Before scaling:\n";
    sopin::printShapes(std::cout, shapes);

    sopin::point_t origin = {0.0, 0.0};
    double factor = 0.0;
    if (!(std::cin >> origin.x >> origin.y >> factor))
    {
      std::cerr << "Error: invalid input\n";
      return 1;
    }
    sopin::scaleAll(shapes, origin, factor);
    if (!sopin::isFiniteFrame(sopin::getTotalFrame(shapes)))
    {
      std::cerr << "Error: scaling result is out of range\n";
      return 1;
    }

    std::cout << "After scaling:\n";
    sopin::printShapes(std::cout, shapes);
  }
  catch (const std::exception& e)
  {
    std::cerr << "Error: " << e.what() << "\n";
    return 1;
  }
  return 0;
}
