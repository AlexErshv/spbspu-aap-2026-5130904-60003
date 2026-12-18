#include "xquare.hpp"
#include <cmath>
#include <stdexcept>

erarslan::Xquare::Xquare(const point_t& center, double side):
  center_(center),
  side_(side)
{
  if (side <= 0.0) {
    throw std::invalid_argument("xquare side must be positive");
  }
}

double erarslan::Xquare::getArea() const
{
  return side_ * side_;
}

erarslan::rectangle_t erarslan::Xquare::getFrameRect() const
{
  const double diagonal = side_ * std::sqrt(2.0);
  return rectangle_t{diagonal, diagonal, center_};
}

void erarslan::Xquare::move(const point_t& point)
{
  center_ = point;
}

void erarslan::Xquare::move(double dx, double dy)
{
  center_.x += dx;
  center_.y += dy;
}

void erarslan::Xquare::scale(double coefficient)
{
  if (coefficient <= 0.0) {
    throw std::invalid_argument("scale coefficient must be positive");
  }
  side_ *= coefficient;
}
