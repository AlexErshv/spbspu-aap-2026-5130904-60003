#include "xquare.hpp"

#include <stdexcept>
#include <cmath>

namespace sardanov
{
  namespace
  {
    const double koren_iz_dvuh = std::sqrt(2.0);
  }
}

sardanov::Xquare::Xquare(const point_t& center, double side)
{
  center_ = center;
  side_ = side;
  if (side <= 0.0)
  {
    throw std::invalid_argument("Side must be positive");
  }
}

double sardanov::Xquare::getArea() const
{
  return side_ * side_;
}

sardanov::rectangle_t sardanov::Xquare::getFrameRect() const
{
  return {side_ * koren_iz_dvuh, side_ * koren_iz_dvuh, center_};
}

void sardanov::Xquare::move(const point_t& pos)
{
  center_ = pos;
}

void sardanov::Xquare::move(double dx, double dy)
{
  center_.x += dx;
  center_.y += dy;
}

void sardanov::Xquare::scaleUnsafely(double factor)
{
  side_ *= factor;
}

sardanov::Shape* sardanov::Xquare::clone() const
{
  return new Xquare(*this);
}
