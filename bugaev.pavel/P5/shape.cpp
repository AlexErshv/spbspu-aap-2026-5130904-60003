#include "shape.hpp"

#include <stdexcept>

void bugaev::Shape::scale(double factor)
{
  if (factor <= 0.0)
  {
    throw std::invalid_argument("scale factor must be positive");
  }

  scaleShape(factor);
}
