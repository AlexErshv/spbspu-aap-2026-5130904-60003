#include "ellipse.hpp"

#include <stdexcept>

namespace khaustov
{
  const double PI = 3.1415926535;

  Ellipse::Ellipse(const point_t& center, double radius_x, double radius_y)
  {
    if (radius_x <= 0 || radius_y <= 0)
    {
      throw std::invalid_argument("Incorrect data");
    }
    center_ = center;
    radius_x_ = radius_x;
    radius_y_ = radius_y;
  }

  double Ellipse::getArea() const
  {
    return PI * radius_x_ * radius_y_;
  }

  rectangle_t Ellipse::getFrameRect() const
  {
    const double width = 2 * radius_x_;
    const double height = 2 * radius_y_;

    const rectangle_t frameRect = {width, height, center_};

    return frameRect;
  }

  void Ellipse::move(const point_t& point)
  {
    center_ = point;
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
      throw std::invalid_argument("Incorrect factor");
    }
    radius_x_ *= factor;
    radius_y_ *= factor;
  }

  Shape* Ellipse::clone() const
  {
    return new Ellipse(*this);
  }
}
