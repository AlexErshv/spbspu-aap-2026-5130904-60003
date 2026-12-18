#include "rectangle.hpp"
#include <stdexcept>

erarslan::Rectangle::Rectangle(const point_t& center, double width, double height):
  center_(center),
  width_(width),
  height_(height)
{
  if (width <= 0.0 || height <= 0.0) {
    throw std::invalid_argument("rectangle sides must be positive");
  }
}

double erarslan::Rectangle::getArea() const
{
  return width_ * height_;
}

erarslan::rectangle_t erarslan::Rectangle::getFrameRect() const
{
  return rectangle_t{width_, height_, center_};
}

void erarslan::Rectangle::move(const point_t& point)
{
  center_ = point;
}

void erarslan::Rectangle::move(double dx, double dy)
{
  center_.x += dx;
  center_.y += dy;
}

void erarslan::Rectangle::scale(double coefficient)
{
  if (coefficient <= 0.0) {
    throw std::invalid_argument("scale coefficient must be positive");
  }
  width_ *= coefficient;
  height_ *= coefficient;
}
