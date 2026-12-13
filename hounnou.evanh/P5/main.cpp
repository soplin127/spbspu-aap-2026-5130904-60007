#include "rectangle.hpp"
#include "ring.hpp"
#include "square.hpp"

#include <cmath>
#include <iomanip>
#include <iostream>
#include <stdexcept>

namespace {
  constexpr double zero = 0.0;
  constexpr double one = 1.0;
  constexpr double divider = 2.0;
  constexpr int first_index = 0;
  constexpr int second_index = 1;
  constexpr int first_figure_number = 1;

  constexpr double rectangle1_width = 4.0;
  constexpr double rectangle1_height = 2.0;
  constexpr double rectangle1_x = 1.0;
  constexpr double rectangle1_y = 2.0;

  constexpr double rectangle2_width = 6.0;
  constexpr double rectangle2_height = 3.0;
  constexpr double rectangle2_x = -3.0;
  constexpr double rectangle2_y = 1.0;

  constexpr double square1_side = 3.0;
  constexpr double square1_x = 4.0;
  constexpr double square1_y = 2.0;

  constexpr double square2_side = 5.0;
  constexpr double square2_x = -2.0;
  constexpr double square2_y = -3.0;

  constexpr double ring1_outer_radius = 5.0;
  constexpr double ring1_inner_radius = 2.0;
  constexpr double ring1_x = 3.0;
  constexpr double ring1_y = -2.0;

  constexpr double ring2_outer_radius = 4.0;
  constexpr double ring2_inner_radius = 1.5;
  constexpr double ring2_x = -5.0;
  constexpr double ring2_y = 3.0;
}

void printShape(const Shape &shape)
{
  const rectangle_t frame = shape.getFrameRect();

  std::cout << "Area: " << shape.getArea() << '\n';

  std::cout << "Frame rectangle:\n";
  std::cout << "  Width: " << frame.width << '\n';
  std::cout << "  Height: " << frame.height << '\n';
  std::cout << "  Center: (" << frame.pos.x << ", " << frame.pos.y << ")\n";
}

void printAll(Shape *shapes[], int count)
{
  double total_area = zero;

  for (int i = first_index; i < count; ++i) {
    std::cout << "\nFigure " << i + first_figure_number << ":\n";

    printShape(*shapes[i]);

    total_area += shapes[i]->getArea();
  }

  std::cout << "\nTotal area: " << total_area << '\n';

  const rectangle_t first_frame = shapes[first_index]->getFrameRect();

  double min_x = first_frame.pos.x - first_frame.width / divider;
  double max_x = first_frame.pos.x + first_frame.width / divider;
  double min_y = first_frame.pos.y - first_frame.height / divider;
  double max_y = first_frame.pos.y + first_frame.height / divider;

  for (int i = second_index; i < count; ++i) {
    const rectangle_t frame = shapes[i]->getFrameRect();

    const double left = frame.pos.x - frame.width / divider;
    const double right = frame.pos.x + frame.width / divider;
    const double bottom = frame.pos.y - frame.height / divider;
    const double top = frame.pos.y + frame.height / divider;

    if (left < min_x) {
      min_x = left;
    }

    if (right > max_x) {
      max_x = right;
    }

    if (bottom < min_y) {
      min_y = bottom;
    }

    if (top > max_y) {
      max_y = top;
    }
  }

  std::cout << "\nOverall frame rectangle:\n";
  std::cout << "  Width: " << max_x - min_x << '\n';
  std::cout << "  Height: " << max_y - min_y << '\n';
  std::cout << "  Center: (" << (min_x + max_x) / divider << ", " << (min_y + max_y) / divider << ")\n";
}

void scaleAll(Shape *shapes[], int count, point_t fixed_point, double factor)
{
  for (int i = first_index; i < count; ++i) {
    const rectangle_t frame = shapes[i]->getFrameRect();

    const double dx = (factor - one) * (frame.pos.x - fixed_point.x);

    const double dy = (factor - one) * (frame.pos.y - fixed_point.y);

    shapes[i]->move(dx, dy);
    shapes[i]->scale(factor);
  }
}

int main()
{
  try {
    std::cout << std::fixed << std::setprecision(2);

    Rectangle rectangle1(rectangle1_width, rectangle1_height, {rectangle1_x, rectangle1_y});

    Rectangle rectangle2(rectangle2_width, rectangle2_height, {rectangle2_x, rectangle2_y});

    Square square1(square1_side, {square1_x, square1_y});

    Square square2(square2_side, {square2_x, square2_y});

    Ring ring1(ring1_outer_radius, ring1_inner_radius, {ring1_x, ring1_y});

    Ring ring2(ring2_outer_radius, ring2_inner_radius, {ring2_x, ring2_y});

    Shape *shapes[] = {&rectangle1, &rectangle2, &square1, &square2, &ring1, &ring2};

    const int count = static_cast< int >(sizeof(shapes) / sizeof(shapes[first_index]));

    std::cout << "===== BEFORE SCALING =====\n";

    printAll(shapes, count);

    point_t fixed_point{};

    std::cout << "\nEnter the fixed point (x y): ";

    if (!(std::cin >> fixed_point.x >> fixed_point.y) || !std::isfinite(fixed_point.x)
        || !std::isfinite(fixed_point.y)) {
      throw std::invalid_argument("Invalid point coordinates");
    }

    double factor = zero;

    std::cout << "Enter the scaling factor: ";

    if (!(std::cin >> factor) || !std::isfinite(factor) || factor <= zero) {
      throw std::invalid_argument("Invalid scaling factor");
    }

    scaleAll(shapes, count, fixed_point, factor);

    std::cout << "\n===== AFTER SCALING =====\n";

    printAll(shapes, count);
  } catch (const std::exception &error) {
    std::cerr << "Error: " << error.what() << '\n';
    return 1;
  }

  return 0;
}
