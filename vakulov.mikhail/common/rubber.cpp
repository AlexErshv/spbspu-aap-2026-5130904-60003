#include "rubber.hpp"

#include <cmath>
#include <stdexcept>

vakulov::Rubber::Rubber(
    const point_t& outer_center, const double outer_radius, const point_t& inner_center, const double inner_radius):
  inner_center_(inner_center),
  outer_offset_{outer_center.x - inner_center.x, outer_center.y - inner_center.y},
  outer_radius_(outer_radius),
  inner_radius_(inner_radius)
{
  if ((inner_radius <= 0.0) || (outer_radius <= inner_radius))
  {
    throw std::invalid_argument("inv rubber radii");
  }
  const double distance = std::hypot(outer_offset_.x, outer_offset_.y);
  const double relative_diff = 1e-12;
  const double tolerance = relative_diff * outer_radius;
  if ((distance <= tolerance) || (distance >= outer_radius - inner_radius))
  {
    throw std::invalid_argument("inv rubber centers");
  }
}

vakulov::Shape* vakulov::Rubber::clone() const
{
  return new Rubber(*this);
}

double vakulov::Rubber::getArea() const
{
  const double pi = 3.1415;
  return pi * (outer_radius_ * outer_radius_ - inner_radius_ * inner_radius_);
}

vakulov::rectangle_t vakulov::Rubber::getFrameRect() const
{
  const double diam_mult = 2.0;
  const double diameter = outer_radius_ * diam_mult;
  const point_t outer_center{inner_center_.x + outer_offset_.x, inner_center_.y + outer_offset_.y};
  return {diameter, diameter, outer_center};
}

void vakulov::Rubber::move(const point_t& pos)
{
  inner_center_ = pos;
}

void vakulov::Rubber::move(const double dx, const double dy)
{
  move({inner_center_.x + dx, inner_center_.y + dy});
}

void vakulov::Rubber::scaleShape(const double mult)
{
  outer_offset_.x *= mult;
  outer_offset_.y *= mult;
  outer_radius_ *= mult;
  inner_radius_ *= mult;
}
