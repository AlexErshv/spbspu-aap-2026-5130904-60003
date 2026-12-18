#ifndef COMPOSITE_METHODS_HPP
#define COMPOSITE_METHODS_HPP

#include "../common/base-types.hpp"
#include "composite-shape.hpp"

namespace ivanova
{
  void scaleAroundPoint(Shape* shape, point_t center, double factor);
  double getTotalArea(const CompositeShape& composite);
  rectangle_t getTotalFrameRect(const CompositeShape& composite);
  void printCompositeInfo(const CompositeShape& composite);
  void scaleCompositeAroundPoint(CompositeShape& composite, const point_t& center, double factor);
}

#endif
