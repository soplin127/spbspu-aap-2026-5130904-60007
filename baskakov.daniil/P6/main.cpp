#include <cstddef>
#include <iostream>
#include <stdexcept>
#include <utility>
#include "../common/diamond.hpp"
#include "../common/rectangle.hpp"
#include "composite-shape.hpp"

int main()
{
  constexpr std::size_t init_cap = 4;
  constexpr double rect1_w = 4.0;
  constexpr double rect1_h = 2.0;
  constexpr double rect1_x = 1.0;
  constexpr double rect1_y = 1.0;
  constexpr double diam_dx = 6.0;
  constexpr double diam_dy = 4.0;
  constexpr double diam_x = -2.0;
  constexpr double diam_y = 0.0;
  constexpr double rect2_w = 2.0;
  constexpr double rect2_h = 2.0;
  constexpr double rect2_x = 0.0;
  constexpr double rect2_y = 3.0;
  constexpr double move_dx = 2.0;
  constexpr double move_dy = -1.0;
  constexpr double scale_k = 2.0;

  try {
    baskakov::CompositeShape composite;
    composite.reserve(init_cap);
    composite.append(new baskakov::Rectangle(rect1_w, rect1_h, {rect1_x, rect1_y}));
    composite.preappend(new baskakov::Diamond(diam_dx, diam_dy, {diam_x, diam_y}));
    composite.add(1, baskakov::Rectangle(rect2_w, rect2_h, {rect2_x, rect2_y}));
    composite.shrink();

    baskakov::rectangle_t frame = composite.getFrameRect();
    std::cout << "Size: " << composite.size() << "\n";
    std::cout << "Area: " << composite.getArea() << "\n";
    std::cout << "Frame: " << frame.width << " " << frame.height << " (" << frame.pos.x << ", " << frame.pos.y << ")\n";

    composite.move(move_dx, move_dy);
    composite.scale(scale_k);
    frame = composite.getFrameRect();
    std::cout << "Scaled area: " << composite.getArea() << "\n";
    std::cout << "Scaled frame: " << frame.width << " " << frame.height << " (" << frame.pos.x << ", " << frame.pos.y
              << ")\n";

    baskakov::CompositeShape copy(composite);
    copy.dropFirst();
    copy.dropLast();
    copy.remove(0);

    const baskakov::CompositeShape moved(std::move(composite));
    std::cout << "Moved size: " << moved.size() << "\n";
    std::cout << "First area: " << moved.first().getArea() << "\n";
    std::cout << "Last area: " << moved.last().getArea() << "\n";
    std::cout << "At(1) area: " << moved.at(1).getArea() << "\n";
    std::cout << "Get(1) area: " << moved.get(1).getArea() << "\n";
  } catch (const std::exception &) {
    std::cerr << "Error\n";
    return 1;
  }

  return 0;
}
