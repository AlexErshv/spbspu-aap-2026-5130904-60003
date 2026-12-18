#include "ring.hpp"
#include <iostream>

lagunov::Ring::Ring(double r1, double r2, const point_t& center):
  r1_{r1},
  r2_{r2},
  center_{center}
{
  if (r1 <= 0.0 || r2 <= 0.0)
  {
    throw std::invalid_argument("ERROR: radiuses must be greater than 0\n");
  }
  if (std::abs(r1 - r2) <= EPSILON)
  {
    throw std::invalid_argument("ERROR: radiuses cannot be equal\n");
  }
}

double lagunov::Ring::getArea() const
{
  const double area = std::abs(PI * r1_ * r1_ - PI * r2_ * r2_);
  return area;
}

lagunov::rectangle_t lagunov::Ring::getFrameRect() const
{
  const double side = 2 * std::max(r1_, r2_);
  return {side, side, center_};
}

void lagunov::Ring::move(const point_t& new_pos)
{
  center_ = new_pos;
}

void lagunov::Ring::move(double dx, double dy)
{
  center_.x += dx;
  center_.y += dy;
}

lagunov::Shape* lagunov::Ring::clone() const
{
  return new lagunov::Ring(*this);
}

void lagunov::Ring::scaleUnsafely(double ratio)
{
  r1_ *= ratio;
  r2_ *= ratio;
}
