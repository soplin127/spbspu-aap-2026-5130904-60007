#include <cstddef>
#include <iostream>
#include <stdexcept>
#include <utility>
#include "../common/diamond.hpp"
#include "../common/rectangle.hpp"
#include "composite-shape.hpp"

namespace {
  void printCompositeInfo(std::ostream& out, const baskakov::CompositeShape& composite)
  {
    const baskakov::rectangle_t frame = composite.getFrameRect();
    out << "Total area: " << composite.getArea() << "\n";
    out << "Frame: " << frame.width << " " << frame.height << " (" << frame.pos.x << ", " << frame.pos.y << ")\n";
    for (std::size_t i = 0; i < composite.size(); ++i) {
      const baskakov::rectangle_t item_frame = composite.at(i).getFrameRect();
      out << "Shape " << i << ": area=" << composite.at(i).getArea() << " frame=(" << item_frame.width << ", "
          << item_frame.height << ", " << item_frame.pos.x << ", " << item_frame.pos.y << ")\n";
    }
  }

  void scaleAroundPoint(baskakov::CompositeShape& composite, const baskakov::point_t& center, double k)
  {
    if (k <= 0.0) {
      throw std::invalid_argument("Invalid scale factor");
    }
    const baskakov::point_t pos = composite.getFrameRect().pos;
    composite.move((pos.x - center.x) * (k - 1.0), (pos.y - center.y) * (k - 1.0));
    composite.scale(k);
  }
}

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

  try {
    baskakov::CompositeShape composite;
    composite.reserve(init_cap);
    composite.append(new baskakov::Rectangle(rect1_w, rect1_h, {rect1_x, rect1_y}));
    composite.preappend(new baskakov::Diamond(diam_dx, diam_dy, {diam_x, diam_y}));
    composite.add(1, baskakov::Rectangle(rect2_w, rect2_h, {rect2_x, rect2_y}));
    composite.shrink();

    baskakov::CompositeShape copy(composite);
    copy.dropFirst();
    copy.dropLast();
    copy.remove(0);

    baskakov::CompositeShape moved(std::move(composite));
    printCompositeInfo(std::cout, moved);

    double x = 0.0;
    double y = 0.0;
    double k = 0.0;
    if (!(std::cin >> x >> y >> k)) {
      std::cerr << "Invalid input\n";
      return 1;
    }

    scaleAroundPoint(moved, {x, y}, k);
    printCompositeInfo(std::cout, moved);
  } catch (const std::exception&) {
    std::cerr << "Invalid scale factor\n";
    return 1;
  }

  return 0;
}
