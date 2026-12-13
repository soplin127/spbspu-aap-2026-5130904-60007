#include "shape-utils.hpp"

#include <algorithm>
#include <stdexcept>

namespace
{
  const double zero{0.0};
  const double half{0.5};
}

void isoScale(Shape *const shape, const point_t &p, double k)
{
  if (!shape)
  {
    throw std::invalid_argument("isoScale: null shape");
  }
  if (k <= zero)
  {
    throw std::invalid_argument("isoScale: scale factor must be positive");
  }
  const point_t before{shape->getFrameRect().pos};
  shape->move(p);
  shape->scale(k);
  shape->move((before.x - p.x) * k, (before.y - p.y) * k);
}

rectangle_t totalFrame(Shape *const *const shapes, std::size_t n)
{
  if (!shapes || n == 0)
  {
    return {zero, zero, {zero, zero}};
  }

  double left{zero};
  double right{zero};
  double bottom{zero};
  double top{zero};
  bool initialized{false};

  for (std::size_t i{0}; i < n; ++i)
  {
    if (!shapes[i])
    {
      continue;
    }
    const rectangle_t r{shapes[i]->getFrameRect()};
    const double l{r.pos.x - r.width * half};
    const double rr{r.pos.x + r.width * half};
    const double b{r.pos.y - r.height * half};
    const double t{r.pos.y + r.height * half};

    if (!initialized)
    {
      left = l;
      right = rr;
      bottom = b;
      top = t;
      initialized = true;
    }
    else
    {
      left = std::min(left, l);
      right = std::max(right, rr);
      bottom = std::min(bottom, b);
      top = std::max(top, t);
    }
  }

  return {right - left, top - bottom, {(left + right) * half, (bottom + top) * half}};
}
