#ifndef COMPOSITE_METHODS_HPP
#define COMPOSITE_METHODS_HPP

#include "../common/base-types.hpp"
#include "composite-shape.hpp"

namespace khaustov
{
  void scaleShapes(CompositeShape& figures, const point_t& scale_point, double factor);
  void printInfo(const CompositeShape& figures);
}

#endif
