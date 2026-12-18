#ifndef SHAPE_UTILS_HPP
#define SHAPE_UTILS_HPP

#include "base-types.hpp"
#include "shape.hpp"

namespace sardanov
{
  void scaleShape(Shape& shape, const point_t& point, double factor);
  rectangle_t uniteFrameRects(const rectangle_t& first, const rectangle_t& second);
  void printFrameRect(const rectangle_t& frame);
}

#endif
