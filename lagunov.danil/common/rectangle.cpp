#include "rectangle.hpp"
#include <iostream>

lagunov::Rectangle::Rectangle(double width, double height, const point_t& center):
  rect_{width, height, center}
{
  if (width <= 0.0 || height <= 0.0)
  {
    throw std::invalid_argument("ERROR: size must be greater than 0\n");
  }
}

double lagunov::Rectangle::getArea() const
{
  const double area = rect_.width * rect_.height;
  return area;
}

lagunov::rectangle_t lagunov::Rectangle::getFrameRect() const
{
  return rect_;
}

void lagunov::Rectangle::move(const point_t& new_pos)
{
  rect_.pos = new_pos;
}

void lagunov::Rectangle::move(double dx, double dy)
{
  rect_.pos.x += dx;
  rect_.pos.y += dy;
}

lagunov::Shape* lagunov::Rectangle::clone() const
{
  return new lagunov::Rectangle(*this);
}

void lagunov::Rectangle::scaleUnsafely(double ratio)
{
  rect_.width *= ratio;
  rect_.height *= ratio;
}
