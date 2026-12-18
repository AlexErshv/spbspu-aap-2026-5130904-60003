#include "shape.hpp"
#include <iostream>

void lagunov::Shape::scale(double ratio)
{
  if (!(ratio > 0.0))
  {
    throw std::invalid_argument("ERROR: ratio must be greater than 0\n");
  }
  scaleUnsafely(ratio);
}
