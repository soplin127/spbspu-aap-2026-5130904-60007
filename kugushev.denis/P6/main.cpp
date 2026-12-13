#include "composite-shape.hpp"

#include "../common/diamond.hpp"
#include "../common/ellipse.hpp"
#include "../common/rectangle.hpp"

#include <algorithm>
#include <cstddef>
#include <exception>
#include <iostream>

namespace kugushev
{
  void printShapes(const CompositeShape& shapes)
  {
    constexpr double half = 0.5;
    const rectangle_t first = shapes.at(0).getFrameRect();

    double left = first.pos.x - first.width * half;
    double right = first.pos.x + first.width * half;
    double bottom = first.pos.y - first.height * half;
    double top = first.pos.y + first.height * half;
    double total_area = 0.0;

    for (std::size_t i = 0; i < shapes.size(); ++i)
    {
      const Shape& shape = shapes.at(i);
      const double area = shape.getArea();
      const rectangle_t frame = shape.getFrameRect();

      total_area += area;
      left = std::min(left, frame.pos.x - frame.width * half);
      right = std::max(right, frame.pos.x + frame.width * half);
      bottom = std::min(bottom, frame.pos.y - frame.height * half);
      top = std::max(top, frame.pos.y + frame.height * half);

      std::cout << "Фигура " << i + 1 << '\n'
                << "Площадь: " << area << '\n'
                << "Центр рамки: (" << frame.pos.x << ", " << frame.pos.y << ")\n"
                << "Ширина: " << frame.width << '\n'
                << "Высота: " << frame.height << '\n';
    }

    std::cout << "Суммарная площадь: " << total_area << '\n'
              << "Общая рамка" << "\n"
              << "Центр: (" << (left + right) * half << ", " << (bottom + top) * half << ")\n"
              << "Ширина: " << right - left << '\n'
              << "Высота: " << top - bottom << '\n';
  }

  void scaleShapes(CompositeShape& shapes, point_t pivot, double factor)
  {
    for (std::size_t i = 0; i < shapes.size(); ++i)
    {
      Shape& shape = shapes.at(i);
      const point_t center = shape.getFrameRect().pos;
      const point_t new_center{pivot.x + (center.x - pivot.x) * factor, pivot.y + (center.y - pivot.y) * factor};

      shape.scale(factor);
      shape.move(new_center);
    }
  }
}

int main()
{
  constexpr kugushev::point_t rect_center{2.0, 3.0};
  constexpr double rect_width = 4.0;
  constexpr double rect_height = 2.0;
  constexpr kugushev::point_t diamond_center{3.0, 4.0};
  constexpr double diamond_xdiag = 2.0;
  constexpr double diamond_ydiag = 3.0;
  constexpr kugushev::point_t ellipse_center{4.0, 5.0};
  constexpr double ellipse_radius_x = 2.0;
  constexpr double ellipse_radius_y = 3.0;

  kugushev::point_t pivot{};
  double factor = 0.0;

  std::cout << "Введите x, y и коэффициент масштабирования:" << "\n";
  if (!(std::cin >> pivot.x >> pivot.y >> factor) || factor <= 0.0)
  {
    std::cerr << "Ошибка: введите две координаты и положительный коэффициент" << "\n";
    return 1;
  }

  try
  {
    const kugushev::Rectangle rect{rect_center, rect_width, rect_height};
    const kugushev::Diamond diamond{diamond_center, diamond_xdiag, diamond_ydiag};
    const kugushev::Ellipse ellipse{ellipse_center, ellipse_radius_x, ellipse_radius_y};

    kugushev::CompositeShape shapes;
    shapes.append(rect);
    shapes.append(diamond);
    shapes.append(ellipse);

    std::cout << "До масштабирования" << "\n";
    kugushev::printShapes(shapes);

    kugushev::scaleShapes(shapes, pivot, factor);

    std::cout << "\n" << "После масштабирования" << "\n";
    kugushev::printShapes(shapes);
  }
  catch (const std::exception& error)
  {
    std::cerr << "Ошибка: " << error.what() << '\n';
    return 1;
  }

  return 0;
}
