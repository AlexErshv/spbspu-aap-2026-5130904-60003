#ifndef SOMOV_HPP
#define SOMOV_HPP

#include <cstddef>
#include "base-types.hpp"

namespace somov
{
  class Shape;

  const int correctExit = 0;
  const int incorrectParam = 1;
  const int internalError = 2;

  double findMin(double x1, double x2, double x3);
  double findMax(double x1, double x2, double x3);
  void printRectangle(const rectangle_t& rect);
  void scaleByDot(Shape& shape, const point_t& dot, double factor);
  rectangle_t getBigFrameRect(const Shape* const* shapes, std::size_t count);
}

#endif
