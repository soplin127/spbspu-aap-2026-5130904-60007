#ifndef SHAPE_UTILS_HPP
#define SHAPE_UTILS_HPP

#include <cstddef>

#include <shape.hpp>

void isoScale(Shape *shape, const point_t &p, double k);
rectangle_t totalFrame(Shape *const *shapes, std::size_t n);

#endif
