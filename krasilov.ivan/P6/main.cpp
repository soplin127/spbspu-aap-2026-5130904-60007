#include <cstddef>
#include <exception>
#include <iostream>
#include <stdexcept>

#include "../common/rectangle.hpp"
#include "../common/ring.hpp"
#include "../common/shape-utils.hpp"
#include "../common/square.hpp"
#include "composite-shape.hpp"

namespace
{
  const double zero{0.0};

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

  void printFrame(const rectangle_t &r)
  {
    std::cout << "width=" << r.width << " height=" << r.height;
    std::cout << " pos=(" << r.pos.x << ", " << r.pos.y << ")\n";
  }

  void report(const CompositeShape &shapes)
  {
    for (std::size_t i{0}; i < shapes.size(); ++i)
    {
      std::cout << "Shape " << i + 1 << ": area = " << shapes.get(i).getArea() << ", frame: ";
      printFrame(shapes.get(i).getFrameRect());
    }
    std::cout << "Total area = " << shapes.getArea() << "\n";
    std::cout << "Total frame: ";
    printFrame(shapes.getFrameRect());
  }

  void scaleAll(CompositeShape &shapes, const point_t &p, double k)
  {
    if (k <= zero)
    {
      throw std::invalid_argument("scaleAll: scale factor must be positive");
    }
    for (std::size_t i{0}; i < shapes.size(); ++i)
    {
      isoScale(&shapes.get(i), p, k);
    }
  }
}

int main()
{
  CompositeShape shapes;

  try
  {
    shapes.append(Rectangle(rect_width, rect_height, rect_center));
    shapes.append(Square(sq1_side, sq1_center));
    shapes.append(Square::fromCorner(sq2_side, sq2_corner));
    shapes.append(Ring(ring1_outer, ring1_inner, ring1_center));
    shapes.append(Ring(ring2_outer, ring2_inner, ring2_center));
  }
  catch (const std::exception &e)
  {
    std::cerr << "Cannot create shape: " << e.what() << "\n";
    return 1;
  }

  std::cout << "Before scaling:\n";
  report(shapes);

  point_t p{zero, zero};
  double k{zero};
  if (!(std::cin >> p.x >> p.y >> k))
  {
    std::cerr << "Unexpected input\n";
    return 1;
  }

  try
  {
    scaleAll(shapes, p, k);
  }
  catch (const std::exception &e)
  {
    std::cerr << "Scaling failed: " << e.what() << "\n";
    return 1;
  }

  std::cout << "After scaling:\n";
  report(shapes);
  return 0;
}
