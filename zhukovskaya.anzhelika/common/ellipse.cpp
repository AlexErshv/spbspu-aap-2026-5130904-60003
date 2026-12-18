#include "ellipse.hpp"
#include <iostream>
#include <stdexcept>
#include <new>
namespace zhukovskaya
{
  Ellipse::Ellipse(double rx, double ry, const point_t& cent):
    rx_(rx),
    ry_(ry),
    centr_(cent)
  {
    if (rx <= 0 || ry <= 0)
    {
      throw std::invalid_argument("radiuses must be >0");
    }
  }

  double Ellipse::getArea() const
  {
    const double pi = 3.14159265;
    return pi * rx_ * ry_;
  }

  rectangle_t Ellipse::getFrameRect() const
  {
    return {2 * rx_, 2 * ry_, centr_};
  }

  void Ellipse::move(double dx, double dy)
  {
    centr_.x += dx;
    centr_.y += dy;
  }

  void Ellipse::move(const point_t& new_place)
  {
    centr_ = new_place;
  }

  void Ellipse::scaleUnsafely(double ratio)
  {
    rx_ *= ratio;
    ry_ *= ratio;
  }

  Shape* Ellipse::copy() const
  {
    return new Ellipse(*this);
  }
}
