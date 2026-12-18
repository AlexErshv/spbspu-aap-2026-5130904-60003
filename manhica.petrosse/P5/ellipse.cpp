#include "ellipse.hpp"

#include <stdexcept>

namespace manhica
{
  namespace
  {
    constexpr double PI = 3.14159265358979323846;
    constexpr double TWO = 2.0;
  }

  Ellipse::Ellipse(const point_t &center, double radius_x, double radius_y):
    center_(center),
    radius_x_(radius_x),
    radius_y_(radius_y)
  {
    if (radius_x_ <= 0.0 || radius_y_ <= 0.0)
    {
      throw std::invalid_argument("Ellipse radii must be positive");
    }
  }

  double Ellipse::getArea() const
  {
    return PI * radius_x_ * radius_y_;
  }

  rectangle_t Ellipse::getFrameRect() const
  {
    return {TWO * radius_x_, TWO * radius_y_, center_};
  }

  void Ellipse::move(const point_t &point)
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
    if (factor <= 0.0)
    {
      throw std::invalid_argument("Scale factor must be positive");
    }

    radius_x_ *= factor;
    radius_y_ *= factor;
  }
}
