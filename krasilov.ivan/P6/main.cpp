#include <cstddef>
#include <iostream>
#include <stdexcept>

#include "../common/ellipse.hpp"
#include "../common/rectangle.hpp"
#include "../common/triangle.hpp"
#include "composite-shape.hpp"

namespace {

  void printFrame(const rectangle_t& r)
  {
    std::cout << "width=" << r.width << " height=" << r.height << " center=(" << r.pos.x << ", " << r.pos.y << ")";
  }

  void report(const char* const title, const char* const* const names, const CompositeShape& shapes)
  {
    std::cout << "--- " << title << " ---\n";
    for (std::size_t i = 0; i < shapes.size(); ++i) {
      std::cout << names[i] << ": area=" << shapes.get(i).getArea() << ", frame: ";
      printFrame(shapes.get(i).getFrameRect());
      std::cout << "\n";
    }
    std::cout << "total area=" << shapes.getArea() << "\n";
    std::cout << "total frame: ";
    printFrame(shapes.getFrameRect());
    std::cout << "\n";
  }

  void scaleAll(CompositeShape& shapes, const point_t& p, double k)
  {
    if (!(k > 0.0)) {
      throw std::invalid_argument("scale coefficient must be positive");
    }
    for (std::size_t i = 0; i < shapes.size(); ++i) {
      scaleAbout(shapes.get(i), p, k);
    }
  }

}

int main()
{
  const point_t RECT_POS = {0.0, 0.0};
  const double RECT_WIDTH = 4.0;
  const double RECT_HEIGHT = 2.0;
  const point_t ELLIPSE_POS = {5.0, 1.0};
  const double ELLIPSE_RX = 3.0;
  const double ELLIPSE_RY = 1.5;
  const point_t TRI_A = {-3.0, -2.0};
  const point_t TRI_B = {-1.0, -2.0};
  const point_t TRI_C = {-2.0, 3.0};

  CompositeShape shapes;
  shapes.append(Rectangle(RECT_POS, RECT_WIDTH, RECT_HEIGHT));
  shapes.append(Ellipse(ELLIPSE_POS, ELLIPSE_RX, ELLIPSE_RY));
  shapes.append(Triangle(TRI_A, TRI_B, TRI_C));
  const char* const names[] = {"Rectangle", "Ellipse", "Triangle"};

  report("before scaling", names, shapes);

  point_t p{};
  double k = 0.0;
  std::cout << "Enter the point (x y) and the scale coefficient: ";
  if (!(std::cin >> p.x >> p.y >> k)) {
    std::cerr << "error: invalid input, expected three numbers\n";
    return 1;
  }

  try {
    scaleAll(shapes, p, k);
  } catch (const std::invalid_argument& e) {
    std::cerr << "error: " << e.what() << "\n";
    return 1;
  }

  report("after scaling", names, shapes);
  return 0;
}
