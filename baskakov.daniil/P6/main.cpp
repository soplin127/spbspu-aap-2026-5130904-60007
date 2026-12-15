#include <iostream>
#include <stdexcept>
#include <utility>
#include <diamond.hpp>
#include <rectangle.hpp>
#include "composite-shape.hpp"

int main()
{
  try {
    baskakov::CompositeShape composite;
    composite.reserve(4);
    composite.append(new baskakov::Rectangle(4.0, 2.0, {1.0, 1.0}));
    composite.preappend(new baskakov::Diamond(6.0, 4.0, {-2.0, 0.0}));
    composite.add(1, baskakov::Rectangle(2.0, 2.0, {0.0, 3.0}));
    composite.shrink();

    baskakov::rectangle_t frame = composite.getFrameRect();
    std::cout << "Size: " << composite.size() << "\n";
    std::cout << "Area: " << composite.getArea() << "\n";
    std::cout << "Frame: " << frame.width << " " << frame.height << " (" << frame.pos.x << ", " << frame.pos.y << ")\n";

    composite.move(2.0, -1.0);
    composite.scale(2.0);
    frame = composite.getFrameRect();
    std::cout << "Scaled area: " << composite.getArea() << "\n";
    std::cout << "Scaled frame: " << frame.width << " " << frame.height << " (" << frame.pos.x << ", " << frame.pos.y
              << ")\n";

    baskakov::CompositeShape copy(composite);
    copy.dropFirst();
    copy.dropLast();
    copy.remove(0);

    baskakov::CompositeShape moved(std::move(composite));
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
