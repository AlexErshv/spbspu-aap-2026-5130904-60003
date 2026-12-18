#include "ring.hpp"
#include <cmath>
#include <stdexcept>
#include "base-types.hpp"

ovsyannikov::Ring::Ring(const point_t & pos, double inner_radius, double outer_radius):
  pos_(pos),
  inner_radius_(inner_radius),
  outer_radius_(outer_radius)
{
  if ((inner_radius_ <= 0.0) || (inner_radius_ >= outer_radius_))
  {
    throw std::invalid_argument("Ring radii must satisfy 0 < inner < outer");
  }
}

double ovsyannikov::Ring::getArea() const
{
  const double pi = std::acos(-1.0);
  return pi * (outer_radius_ - inner_radius_) * (outer_radius_ + inner_radius_);
}

ovsyannikov::rectangle_t ovsyannikov::Ring::getFrameRect() const
{
  const double diameter = 2.0 * outer_radius_;
  return {diameter, diameter, pos_};
}

void ovsyannikov::Ring::move(const point_t & pos)
{
  pos_ = pos;
}

void ovsyannikov::Ring::move(double dx, double dy)
{
  move({pos_.x + dx, pos_.y + dy});
}

void ovsyannikov::Ring::scaleShape(double factor)
{
  inner_radius_ *= factor;
  outer_radius_ *= factor;
}
