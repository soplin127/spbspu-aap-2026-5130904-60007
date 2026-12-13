#include "../common/triangle.hpp"
#include "../common/ellipse.hpp"
#include "../common/rectangle.hpp"

#include <iostream>
#include <cstddef>
#include <algorithm>

namespace sapozhkov
{
  void scaleFrom(Shape* s, point_t p, double k);
  void scaleAll(Shape** shapes, size_t n, point_t p, double k);
  void printInfo(Shape** shapes, size_t n);
  void destroy(Shape** shapes, size_t n);
}

int main()
{
  const size_t count = 3;
  const sapozhkov::point_t leftBottom{0.0, 0.0};
  const sapozhkov::point_t rightTop{4.0, 2.0};
  const sapozhkov::point_t a{-2.0, -2.0};
  const sapozhkov::point_t b{0.0, 4.0};
  const sapozhkov::point_t c{5.0, 0.0};
  const sapozhkov::point_t center{4.0, 4.0};
  const double rx = 2.0;
  const double ry = 3.0;

  sapozhkov::Shape* shapes[count] = {};
  shapes[0] = new sapozhkov::Rectangle(leftBottom, rightTop);
  shapes[1] = new sapozhkov::Triangle(a, b, c);
  shapes[2] = new sapozhkov::Ellipse(center, rx, ry);

  std::cout << "before scaling:\n";
  sapozhkov::printInfo(shapes, count);

  double x = 0.0;
  double y = 0.0;
  double k = 0.0;
  if (!(std::cin >> x >> y >> k) || k <= 0)
  {
    std::cerr << "Error: invalid scaling parameters\n";
    sapozhkov::destroy(shapes, count);
    return 1;
  }

  sapozhkov::scaleAll(shapes, count, {x, y}, k);
  std::cout << "after scaling:\n";
  sapozhkov::printInfo(shapes, count);

  sapozhkov::destroy(shapes, count);
  return 0;
}

namespace
{
  sapozhkov::rectangle_t unite(sapozhkov::rectangle_t a, sapozhkov::rectangle_t b)
  {
    const double minX = std::min(a.pos.x - a.width / 2, b.pos.x - b.width / 2);
    const double maxX = std::max(a.pos.x + a.width / 2, b.pos.x + b.width / 2);
    const double minY = std::min(a.pos.y - a.height / 2, b.pos.y - b.height / 2);
    const double maxY = std::max(a.pos.y + a.height / 2, b.pos.y + b.height / 2);
    return {maxX - minX, maxY - minY, {(minX + maxX) / 2, (minY + maxY) / 2}};
  }

  void printFrame(sapozhkov::rectangle_t r)
  {
    std::cout << "w=" << r.width << " h=" << r.height;
    std::cout << " center=(" << r.pos.x << ", " << r.pos.y << ")\n";
  }
}

void sapozhkov::scaleFrom(Shape* s, point_t p, double k)
{
  const point_t before = s->getFrameRect().pos;
  s->move(p);
  const point_t after = s->getFrameRect().pos;
  const point_t vec = {after.x - before.x, after.y - before.y};
  s->scale(k);
  s->move(-vec.x * k, -vec.y * k);
}

void sapozhkov::scaleAll(Shape** shapes, size_t n, point_t p, double k)
{
  for (size_t i = 0; i < n; ++i)
  {
    scaleFrom(shapes[i], p, k);
  }
}

void sapozhkov::printInfo(Shape** shapes, size_t n)
{
  rectangle_t all = shapes[0]->getFrameRect();
  double total = 0.0;
  for (size_t i = 0; i < n; ++i)
  {
    const rectangle_t frame = shapes[i]->getFrameRect();
    total += shapes[i]->getArea();
    all = unite(all, frame);
    std::cout << "shape " << i << ": area " << shapes[i]->getArea() << ", frame ";
    printFrame(frame);
  }
  std::cout << "total area: " << total << "\ntotal frame ";
  printFrame(all);
}

void sapozhkov::destroy(Shape** shapes, size_t n)
{
  for (size_t i = 0; i < n; ++i)
  {
    delete shapes[i];
  }
}
