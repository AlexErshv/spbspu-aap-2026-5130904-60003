#include "diamond.hpp"
#include <iostream>
#include <stdexcept>

namespace babushkina
{
  const double HALF = 0.5;

  Diamond::Diamond(double d1, double d2, point_t center):
    d1_(d1),
    d2_(d2),
    center_(center)
  {
    if (d1_ <= 0 || d2_ <= 0)
    {
      throw std::invalid_argument("Error: bad size");
    }
  }

  Diamond* Diamond::clone() const
  {
    return new Diamond(*this);
  }

  double Diamond::getArea() const
  {
    return (d1_ * d2_) * HALF;
  }

  rectangle_t Diamond::getFrameRect() const
  {
    return {d1_, d2_, center_};
  }

  void Diamond::move(const point_t& new_pos)
  {
    center_ = new_pos;
  }

  void Diamond::move(double dx, double dy)
  {
    center_.x += dx;
    center_.y += dy;
  }

  void Diamond::scale(double factor)
  {
    if (factor <= 0)
    {
      throw std::invalid_argument("Error: factor must be positive");
    }
    d1_ *= factor;
    d2_ *= factor;
  }
}
