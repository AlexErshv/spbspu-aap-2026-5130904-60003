#include "bubble.hpp"
#include <cmath>
#include <stdexcept>

erarslan::Bubble::Bubble(const point_t& circle_center, double radius, const point_t& anchor):
  circle_center_(circle_center),
  radius_(radius),
  anchor_(anchor)
{
  if (radius <= 0.0) {
    throw std::invalid_argument("bubble radius must be positive");
  }
  const double dx = anchor.x - circle_center.x;
  const double dy = anchor.y - circle_center.y;
  const double distance_squared = dx * dx + dy * dy;
  if (distance_squared == 0.0 || distance_squared >= radius * radius) {
    throw std::invalid_argument("bubble center must be inside the circle and not equal to its center");
  }
}

double erarslan::Bubble::getArea() const
{
  return std::acos(-1.0) * radius_ * radius_;
}

erarslan::rectangle_t erarslan::Bubble::getFrameRect() const
{
  const double diameter = radius_ + radius_;
  return rectangle_t{diameter, diameter, circle_center_};
}

void erarslan::Bubble::move(const point_t& point)
{
  move(point.x - anchor_.x, point.y - anchor_.y);
}

void erarslan::Bubble::move(double dx, double dy)
{
  anchor_.x += dx;
  anchor_.y += dy;
  circle_center_.x += dx;
  circle_center_.y += dy;
}

void erarslan::Bubble::scale(double coefficient)
{
  if (coefficient <= 0.0) {
    throw std::invalid_argument("scale coefficient must be positive");
  }
  circle_center_.x = anchor_.x + (circle_center_.x - anchor_.x) * coefficient;
  circle_center_.y = anchor_.y + (circle_center_.y - anchor_.y) * coefficient;
  radius_ *= coefficient;
}
