#include <iostream>
#include <stdexcept>
#include "rectangle.hpp"
#include "ring.hpp"
#include "ellipse.hpp"

namespace
{
  void printShapeInfo(const volkova::Shape* shape)
  {
    std::cout << "Area: " << shape->getArea() << "\n";
    const volkova::rectangle_t frame = shape->getFrameRect();
    std::cout << "Frame: width = " << frame.width << ", height = " << frame.height << ", center = (" << frame.pos.x
              << ", " << frame.pos.y << ")\n";
  }

  void scaleShapes(volkova::Shape** shapes, size_t count, const volkova::point_t& point, double coefficient)
  {
    for (size_t i = 0; i < count; ++i)
    {
      const volkova::rectangle_t frame = shapes[i]->getFrameRect();
      const volkova::point_t center = frame.pos;

      shapes[i]->move(point);
      shapes[i]->scale(coefficient);

      const double dx = (center.x - point.x) * coefficient;
      const double dy = (center.y - point.y) * coefficient;
      shapes[i]->move(dx, dy);
    }
  }
}

int main()
{
  try
  {
    const double rect_width = 4.0;
    const double rect_height = 2.0;
    volkova::Rectangle rect({0.0, 0.0}, rect_width, rect_height);

    const double ring_center_x = 5.0;
    const double ring_center_y = 5.0;
    const double outer_r = 3.0;
    const double inner_r = 1.5;
    volkova::Ring ring({ring_center_x, ring_center_y}, outer_r, inner_r);

    const double ell_center_x = -3.0;
    const double ell_center_y = 2.0;
    const double ell_radius_x = 2.0;
    const double ell_radius_y = 1.0;
    volkova::Ellipse ellipse({ell_center_x, ell_center_y}, ell_radius_x, ell_radius_y);

    volkova::Shape* shapes[] = {&rect, &ring, &ellipse};
    const size_t count = 3;

    std::cout << "=== Before scaling ===\n";
    double total_area = 0.0;
    for (size_t i = 0; i < count; ++i)
    {
      std::cout << "Shape " << i + 1 << ":\n";
      printShapeInfo(shapes[i]);
      total_area += shapes[i]->getArea();
    }
    std::cout << "Total area: " << total_area << "\n\n";

    double scale_x = 0.0;
    double scale_y = 0.0;
    double coefficient = 0.0;

    std::cout << "Enter scale point (x y) and coefficient: ";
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
    scaleShapes(shapes, count, scale_point, coefficient);

    std::cout << "\n=== After scaling ===\n";
    total_area = 0.0;
    for (size_t i = 0; i < count; ++i)
    {
      std::cout << "Shape " << i + 1 << ":\n";
      printShapeInfo(shapes[i]);
      total_area += shapes[i]->getArea();
    }
    std::cout << "Total area: " << total_area << "\n";

    return 0;
  }
  catch (const std::exception& e)
  {
    std::cerr << e.what() << "\n";
    return 1;
  }
}
