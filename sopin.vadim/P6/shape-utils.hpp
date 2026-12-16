#ifndef SHAPE_UTILS_HPP
#define SHAPE_UTILS_HPP

#include <cstddef>
#include <iosfwd>
#include "../common/shape.hpp"

namespace sopin
{
  void scaleRelative(Shape& shape, const point_t& origin, double factor);
  rectangle_t uniteFrames(const rectangle_t& lhs, const rectangle_t& rhs);
  bool isFiniteFrame(const rectangle_t& frame);
  void printFrame(std::ostream& out, const rectangle_t& frame);
  void printShape(std::ostream& out, std::size_t number, const Shape& shape);
}

#endif
