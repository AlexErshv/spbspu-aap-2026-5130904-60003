#include "rectangle.hpp"

#include <stdexcept>

vakulov::Rectangle::Rectangle(const point_t& center, const double width, const double height):
  center_(center),
  width_(width),
  height_(height)
{
  if ((width <= 0.0) || (height <= 0.0))
  {
    throw std::invalid_argument("inv rect dims");
  }
}

vakulov::Shape* vakulov::Rectangle::clone() const
{
  return new Rectangle(*this);
}

double vakulov::Rectangle::getArea() const
{
  return width_ * height_;
}

vakulov::rectangle_t vakulov::Rectangle::getFrameRect() const
{
  return {width_, height_, center_};
}

void vakulov::Rectangle::move(const point_t& pos)
{
  center_ = pos;
}

void vakulov::Rectangle::move(const double dx, const double dy)
{
  move({center_.x + dx, center_.y + dy});
}

void vakulov::Rectangle::scaleShape(const double mult)
{
  width_ *= mult;
  height_ *= mult;
}
