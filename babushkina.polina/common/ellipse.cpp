#include "ellipse.hpp"
#include <iostream>
#include <stdexcept>

namespace babushkina
{
  const double PI = 3.14;

  Ellipse::Ellipse(double r1, double r2, point_t center):
    r1_(r1),
    r2_(r2),
    center_(center)
  {
    if (r1_ <= 0 || r2_ <= 0)
    {
      throw std::invalid_argument("Error: bad size");
    }
  }

  Ellipse* Ellipse::clone() const
  {
    return new Ellipse(*this);
  }

  double Ellipse::getArea() const
  {
    return r1_ * r2_ * PI;
  }

  rectangle_t Ellipse::getFrameRect() const
  {
    return {2 * r1_, 2 * r2_, center_};
  }

  void Ellipse::move(const point_t& new_pos)
  {
    center_ = new_pos;
  }

  void Ellipse::move(double dx, double dy)
  {
    center_.x += dx;
    center_.y += dy;
  }

  void Ellipse::scale(double factor)
  {
    if (factor <= 0)
    {
      throw std::invalid_argument("Error: factor must be positive");
    }
    r1_ *= factor;
    r2_ *= factor;
  }
}
