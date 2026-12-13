#include <iostream>
#include <stdexcept>
#include "ring.hpp"
#include "ellipse.hpp"
#include "composite_shape.hpp"

namespace
{
  void printShapeInfo(const volkova::Shape& shape)
  {
    std::cout << "Area: " << shape.getArea() << "\n";
    const volkova::rectangle_t frame = shape.getFrameRect();
    std::cout << "Frame: width = " << frame.width << ", height = " << frame.height << ", center = (" << frame.pos.x
              << ", " << frame.pos.y << ")\n";
  }
}

int main()
{
  try
  {
    const volkova::point_t ring_center = {5.0, 5.0};
    const volkova::point_t ellipse_center = {-3.0, 2.0};
    const double ring_outer = 3.0;
    const double ring_inner = 1.5;
    const double ellipse_rx = 2.0;
    const double ellipse_ry = 1.0;

    volkova::Ring ring(ring_center, ring_outer, ring_inner);
    volkova::Ellipse ellipse(ellipse_center, ellipse_rx, ellipse_ry);

    volkova::CompositeShape composite;
    composite.append(&ring);
    composite.append(&ellipse);

    std::cout << "=== Before scaling ===\n";
    std::cout << "Composite size: " << composite.size() << "\n";
    printShapeInfo(composite);
    std::cout << "Total area: " << composite.getArea() << "\n\n";

    for (std::size_t i = 0; i < composite.size(); ++i)
    {
      std::cout << "Shape " << i + 1 << ":\n";
      printShapeInfo(composite.at(i));
    }

    double scale_x = 0.0;
    double scale_y = 0.0;
    double coefficient = 0.0;

    std::cout << "\nEnter scale point (x y) and coefficient: ";
    if (!(std::cin >> scale_x >> scale_y >> coefficient))
    {
      std::cerr << "Invalid input\n";
      return 1;
    }

    if (coefficient <= 0.0)
    {
      std::cerr << "Scale coefficient must be positive\n";
      return 1;
    }

    const volkova::point_t scale_point = {scale_x, scale_y};
    composite.move(scale_point);
    composite.scale(coefficient);

    const volkova::rectangle_t frame = composite.getFrameRect();
    const double dx = (frame.pos.x - scale_point.x) * (1.0 - 1.0 / coefficient);
    const double dy = (frame.pos.y - scale_point.y) * (1.0 - 1.0 / coefficient);
    composite.move(-dx, -dy);

    std::cout << "\n=== After scaling ===\n";
    std::cout << "Composite size: " << composite.size() << "\n";
    printShapeInfo(composite);
    std::cout << "Total area: " << composite.getArea() << "\n\n";

    for (std::size_t i = 0; i < composite.size(); ++i)
    {
      std::cout << "Shape " << i + 1 << ":\n";
      printShapeInfo(composite.at(i));
    }

    return 0;
  }
  catch (const std::exception& e)
  {
    std::cerr << e.what() << "\n";
    return 1;
  }
}
