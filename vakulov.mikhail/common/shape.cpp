#include "shape.hpp"

#include <cmath>
#include <stdexcept>

void vakulov::Shape::scale(const double mult)
{
  if (!std::isfinite(mult) || (mult <= 0.0))
  {
    throw std::invalid_argument("inv scale");
  }
  scaleShape(mult);
}
