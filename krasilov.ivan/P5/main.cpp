#include <cstddef>
#include <exception>
#include <iostream>

#include "../common/rectangle.hpp"
#include "../common/ring.hpp"
#include "../common/shape-utils.hpp"
#include "../common/square.hpp"

namespace
{
  const double zero{0.0};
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

void printFrame(const rectangle_t& r)
{
  std::cout << "width=" << r.width << " height=" << r.height;
  std::cout << " pos=(" << r.pos.x << ", " << r.pos.y << ")\n";
}

void report(Shape* const* const shapes, std::size_t n)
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

void freeShapes(Shape** const shapes, std::size_t n)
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
