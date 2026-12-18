#include "ellipse.hpp"
#include <stdexcept>

namespace ivanova
{
  Ellipse::Ellipse(double r1, double r2, point_t center):
    pos_(center),
    r1_(r1),
    r2_(r2)
  {
    if (r1_ <= 0.0 || r2_ <= 0.0)
    {
      throw std::invalid_argument("Invalid ellipse");
    }
  }

  double Ellipse::getArea() const
  {
    const double pi = 3.14;
    return pi * r1_ * r2_;
  }

  rectangle_t Ellipse::getFrameRect() const
  {
    const double two = 2.0;
    return {r1_ * two, r2_ * two, pos_};
  }

  void Ellipse::move(const point_t& new_pos)
  {
    pos_ = new_pos;
  }

  void Ellipse::move(double delta_x, double delta_y)
  {
    pos_.x += delta_x;
    pos_.y += delta_y;
  }

  void Ellipse::scale(double factor)
  {
    if (factor <= 0.0)
    {
      throw std::invalid_argument("Scale factor must be positive");
    }
    r1_ *= factor;
    r2_ *= factor;
  }

  Shape* Ellipse::clone() const
  {
    return new Ellipse(*this);
  }
}
