#include "rectangle.hpp"

#include <stdexcept>

sardanov::Rectangle::Rectangle(const point_t& center, double width, double height):
  rect_{width, height, center}
{
  if (width <= 0.0 || height <= 0.0)
  {
    throw std::invalid_argument("Width and height must be positive");
  }
}

double sardanov::Rectangle::getArea() const
{
  return rect_.width * rect_.height;
}

sardanov::rectangle_t sardanov::Rectangle::getFrameRect() const
{
  return rect_;
}

void sardanov::Rectangle::move(const point_t& pos)
{
  rect_.pos = pos;
}

void sardanov::Rectangle::move(double dx, double dy)
{
  rect_.pos.x += dx;
  rect_.pos.y += dy;
}

void sardanov::Rectangle::scaleUnsafely(double factor)
{
  rect_.width *= factor;
  rect_.height *= factor;
}

sardanov::Shape* sardanov::Rectangle::clone() const
{
  return new Rectangle(*this);
}
