#include "shape.hpp"
#include <stdexcept>

void sardanov::Shape::scale(double factor)
{
  if (factor <= 0.0)
  {
    throw std::invalid_argument("Scale factor must be positive");
  }
  scaleUnsafely(factor);
}
