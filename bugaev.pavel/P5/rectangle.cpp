#include "rectangle.hpp"

#include <stdexcept>

bugaev::Rectangle::Rectangle(const point_t &center, double width, double height):
  center_(center),
  width_(width),
  height_(height)
{
  if ((width_ <= 0.0) || (height_ <= 0.0))
  {
    throw std::invalid_argument("rectangle sides must be positive");
  }
}

double bugaev::Rectangle::getArea() const
{
  return width_ * height_;
}

bugaev::rectangle_t bugaev::Rectangle::getFrameRect() const
{
  return {width_, height_, center_};
}

void bugaev::Rectangle::move(const point_t &target)
{
  center_ = target;
}

void bugaev::Rectangle::move(double dx, double dy)
{
  center_.x += dx;
  center_.y += dy;
}

void bugaev::Rectangle::scaleShape(double factor)
{
  width_ *= factor;
  height_ *= factor;
}
