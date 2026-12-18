#include "ellipse.hpp"
#include <stdexcept>

namespace polohov
{
  constexpr double pi = 3.14159265358979323846;
  constexpr double diameter_factor = 2.0;

  Ellipse::Ellipse(const point_t &pos, double rad_x, double rad_y):
    pos_(pos),
    rad_x_(rad_x),
    rad_y_(rad_y)
  {
    if (rad_x_ <= 0.0 || rad_y_ <= 0.0)
    {
      throw std::invalid_argument("Wrong radiuses");
    }
  }

  Shape *Ellipse::clone() const
  {
    return new Ellipse(*this);
  }

  double Ellipse::getArea() const
  {
    return pi * rad_x_ * rad_y_;
  }

  rectangle_t Ellipse::getFrameRect() const
  {
    return {diameter_factor * rad_x_, diameter_factor * rad_y_, pos_};
  }

  void Ellipse::move(const point_t &pos)
  {
    pos_ = pos;
  }

  void Ellipse::move(double dx, double dy)
  {
    move({pos_.x + dx, pos_.y + dy});
  }

  void Ellipse::scale(double factor)
  {
    if (factor <= 0.0)
    {
      throw std::invalid_argument("Wrong scale factor");
    }

    rad_x_ *= factor;
    rad_y_ *= factor;
  }
}
