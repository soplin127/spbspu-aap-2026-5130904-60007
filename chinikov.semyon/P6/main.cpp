#include <algorithm>
#include <cstddef>
#include <iostream>
#include <stdexcept>
#include "../common/ellipse.hpp"
#include "../common/rectangle.hpp"
#include "../common/triangle.hpp"
#include "composite-shape.hpp"

namespace chinikov
{
  rectangle_t getTotalFrameRect(const CompositeShape& shapes)
  {
    if (shapes.empty())
    {
      return {0.0, 0.0, {0.0, 0.0}};
    }
    constexpr double half_divisor = 2.0;
    const rectangle_t first = shapes.get(0).getFrameRect();
    double min_x = first.pos.x - first.width / half_divisor;
    double max_x = first.pos.x + first.width / half_divisor;
    double min_y = first.pos.y - first.height / half_divisor;
    double max_y = first.pos.y + first.height / half_divisor;

    for (std::size_t i = 1; i < shapes.size(); ++i)
    {
      const rectangle_t rect = shapes.get(i).getFrameRect();
      min_x = std::min(min_x, rect.pos.x - rect.width / half_divisor);
      max_x = std::max(max_x, rect.pos.x + rect.width / half_divisor);
      min_y = std::min(min_y, rect.pos.y - rect.height / half_divisor);
      max_y = std::max(max_y, rect.pos.y + rect.height / half_divisor);
    }

    const point_t center = {(min_x + max_x) / half_divisor, (min_y + max_y) / half_divisor};
    return {max_x - min_x, max_y - min_y, center};
  }

  void printShapes(std::ostream& out, const CompositeShape& shapes)
  {
    double total_area = 0.0;
    for (std::size_t i = 0; i < shapes.size(); ++i)
    {
      const double area = shapes.get(i).getArea();
      total_area += area;
      const rectangle_t frame = shapes.get(i).getFrameRect();
      out << "Shape " << i + 1 << ": area = " << area;
      out << ", frame = (" << frame.width << ", " << frame.height;
      out << ", {" << frame.pos.x << ", " << frame.pos.y << "})\n";
    }
    const rectangle_t total_frame = getTotalFrameRect(shapes);
    out << "Total area: " << total_area << "\n";
    out << "Total frame: (" << total_frame.width << ", " << total_frame.height;
    out << ", {" << total_frame.pos.x << ", " << total_frame.pos.y << "})\n";
  }

  void scaleShapes(CompositeShape& shapes, const point_t& center, double factor)
  {
    if (factor <= 0.0)
    {
      throw std::invalid_argument("Invalid scale factor");
    }
    for (std::size_t i = 0; i < shapes.size(); ++i)
    {
      const point_t old_frame_pos = shapes.get(i).getFrameRect().pos;
      shapes.get(i).move(center);
      const point_t new_frame_pos = shapes.get(i).getFrameRect().pos;

      const double dx = (old_frame_pos.x - new_frame_pos.x) * factor;
      const double dy = (old_frame_pos.y - new_frame_pos.y) * factor;

      shapes.get(i).scale(factor);
      shapes.get(i).move(dx, dy);
    }
  }
}

int main()
{
  try
  {
    constexpr double rect_width = 5.0;
    constexpr double rect_height = 6.0;
    const chinikov::Rectangle rect({0.0, 0.0}, rect_width, rect_height);

    constexpr double tri_bx = 4.0;
    constexpr double tri_by = 6.0;
    constexpr double tri_cx = 10.0;
    const chinikov::Triangle triang({0.0, 0.0}, {tri_bx, tri_by}, {tri_cx, 0.0});

    constexpr double ell_rx = 10.0;
    constexpr double ell_ry = 5.0;
    const chinikov::Ellipse ell(ell_rx, ell_ry, {0.0, 0.0});

    chinikov::CompositeShape shapes;
    shapes.append(&rect);
    shapes.preappend(&triang);
    shapes.add(1, &ell);

    std::cout << "Before scaling:\n";
    chinikov::printShapes(std::cout, shapes);

    double x = 0.0;
    double y = 0.0;
    double factor = 0.0;
    if (!(std::cin >> x >> y >> factor))
    {
      std::cerr << "Invalid input\n";
      return 1;
    }

    chinikov::scaleShapes(shapes, {x, y}, factor);

    std::cout << "After scaling:\n";
    chinikov::printShapes(std::cout, shapes);
  }
  catch (const std::exception& e)
  {
    std::cerr << e.what() << '\n';
    return 1;
  }

  return 0;
}
