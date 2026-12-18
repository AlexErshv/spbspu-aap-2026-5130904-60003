#include "diamond.hpp"
#include <iostream>

lagunov::Diamond::Diamond(double d1, double d2, const point_t& center):
  d1_{d1},
  d2_{d2},
  center_{center}
{
  if (d1 <= 0.0 || d2 <= 0.0)
  {
    throw std::invalid_argument("ERROR: diagonals must be greater than 0\n");
  }
}

double lagunov::Diamond::getArea() const
{
  const double area = d1_ * d2_ / 2.0;
  return area;
}

lagunov::rectangle_t lagunov::Diamond::getFrameRect() const
{
  return {d1_, d2_, center_};
}

void lagunov::Diamond::move(const point_t& new_pos)
{
  center_ = new_pos;
}

void lagunov::Diamond::move(double dx, double dy)
{
  center_.x += dx;
  center_.y += dy;
}

lagunov::Shape* lagunov::Diamond::clone() const
{
  return new lagunov::Diamond(*this);
}

void lagunov::Diamond::scaleUnsafely(double ratio)
{
  d1_ *= ratio;
  d2_ *= ratio;
}
