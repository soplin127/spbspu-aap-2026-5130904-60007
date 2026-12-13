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
    volkova::rectangle_t frame = shape.getFrameRect();
    std::cout << "Frame: width = " << frame.width << ", height = " << frame.height << ", center = (" << frame.pos.x
              << ", " << frame.pos.y << ")\n";
  }
}

int main()
{
  try
  {
    volkova::Ring ring({5.0, 5.0}, 3.0, 1.5);
    volkova::Ellipse ellipse({-3.0, 2.0}, 2.0, 1.0);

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

    double scaleX = 0.0;
    double scaleY = 0.0;
    double coefficient = 0.0;

    std::cout << "\nEnter scale point (x y) and coefficient: ";
    if (!(std::cin >> scaleX >> scaleY >> coefficient))
    {
      std::cerr << "Invalid input\n";
      return 1;
    }

    if (coefficient <= 0.0)
    {
      std::cerr << "Scale coefficient must be positive\n";
      return 1;
    }

    volkova::point_t scalePoint = {scaleX, scaleY};
    composite.move(scalePoint);
    composite.scale(coefficient);

    volkova::rectangle_t frame = composite.getFrameRect();
    double dx = (frame.pos.x - scalePoint.x) * (1.0 - 1.0 / coefficient);
    double dy = (frame.pos.y - scalePoint.y) * (1.0 - 1.0 / coefficient);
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
