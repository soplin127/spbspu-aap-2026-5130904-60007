#include "composite-shape.hpp"
#include "../common/diamond.hpp"
#include "../common/ellipse.hpp"
#include "../common/rectangle.hpp"

#include <cstddef>
#include <exception>
#include <iostream>
#include <memory>
#include <stdexcept>

namespace shibaev {
  void printFrame(const rectangle_t& frame);
  void resultCout(const CompositeShape& shapes);
  rectangle_t generalFrameRect(const CompositeShape& shapes);
  void scaleShapes(CompositeShape& shapes, point_t center, double factor);
}

int main()
{
  try {
    constexpr double rectangleWidth = 3.0;
    constexpr double rectangleHeight = 6.0;
    constexpr shibaev::point_t rectanglePosition = {-1.0, 7.0};
    const shibaev::Rectangle rectangle{rectangleWidth, rectangleHeight, rectanglePosition};

    constexpr double diamondDiagonal1 = 5.0;
    constexpr double diamondDiagonal2 = 2.0;
    constexpr shibaev::point_t diamondPosition = {5.0, 8.0};
    const shibaev::Diamond diamond{diamondDiagonal1, diamondDiagonal2, diamondPosition};

    constexpr double ellipseRadiusX = 1.0;
    constexpr double ellipseRadiusY = 4.0;
    constexpr shibaev::point_t ellipsePosition = {2.0, -3.0};
    const shibaev::Ellipse ellipse{ellipseRadiusX, ellipseRadiusY, ellipsePosition};

    shibaev::CompositeShape shapes;

    std::unique_ptr< shibaev::Shape > copy(rectangle.clone());
    shapes.append(copy.get());
    copy.release();

    copy.reset(diamond.clone());
    shapes.append(copy.get());
    copy.release();

    copy.reset(ellipse.clone());
    shapes.append(copy.get());
    copy.release();

    std::cout << "---Before---\n";
    shibaev::resultCout(shapes);

    std::cout << "\nEnter the scaling point (x y) and scale factor: ";
    double x = 0.0;
    double y = 0.0;
    double factor = 0.0;

    if (!(std::cin >> x >> y >> factor)) {
      std::cerr << "Invalid input\n";
      return 1;
    }

    shibaev::scaleShapes(shapes, {x, y}, factor);

    std::cout << "\n---After---\n";
    shibaev::resultCout(shapes);
  } catch (const std::exception& e) {
    std::cerr << e.what() << '\n';
    return 1;
  }
}

void shibaev::printFrame(const rectangle_t& frame)
{
  std::cout << frame.width << ' ' << frame.height << "; " << frame.pos.x << ' ' << frame.pos.y << '\n';
}

void shibaev::resultCout(const CompositeShape& shapes)
{
  double sum_area = 0.0;

  std::cout << "Area:\n";
  for (std::size_t i = 0; i < shapes.size(); ++i) {
    const double area = shapes.at(i).getArea();
    std::cout << "  Shape " << i + 1 << ": " << area << '\n';
    sum_area += area;
  }

  std::cout << "Sum Area: " << sum_area << '\n';
  std::cout << "Frame Rectangle:\n";

  for (std::size_t i = 0; i < shapes.size(); ++i) {
    std::cout << "  Shape " << i + 1 << ": ";
    printFrame(shapes.at(i).getFrameRect());
  }

  std::cout << "General Frame Rectangle: ";
  printFrame(generalFrameRect(shapes));
}

shibaev::rectangle_t shibaev::generalFrameRect(const CompositeShape& shapes)
{
  rectangle_t frame = shapes.first().getFrameRect();

  double left = frame.pos.x - frame.width / 2;
  double right = frame.pos.x + frame.width / 2;
  double bottom = frame.pos.y - frame.height / 2;
  double top = frame.pos.y + frame.height / 2;

  for (std::size_t i = 1; i < shapes.size(); ++i) {
    frame = shapes.at(i).getFrameRect();

    const double currentLeft = frame.pos.x - frame.width / 2;
    const double currentRight = frame.pos.x + frame.width / 2;
    const double currentBottom = frame.pos.y - frame.height / 2;
    const double currentTop = frame.pos.y + frame.height / 2;

    if (currentLeft < left) {
      left = currentLeft;
    }
    if (currentRight > right) {
      right = currentRight;
    }
    if (currentBottom < bottom) {
      bottom = currentBottom;
    }
    if (currentTop > top) {
      top = currentTop;
    }
  }

  return rectangle_t{right - left, top - bottom, {(left + right) / 2, (bottom + top) / 2}};
}

void shibaev::scaleShapes(CompositeShape& shapes, point_t center, double factor)
{
  if (factor <= 0) {
    throw std::invalid_argument("Scale factor must be positive");
  }

  for (std::size_t i = 0; i < shapes.size(); ++i) {
    Shape& shape = shapes.at(i);
    const point_t oldCenter = shape.getFrameRect().pos;

    const point_t newCenter
        = {center.x + (oldCenter.x - center.x) * factor, center.y + (oldCenter.y - center.y) * factor};

    shape.scale(factor);
    shape.move(newCenter);
  }
}
