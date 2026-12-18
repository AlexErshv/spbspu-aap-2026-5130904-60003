#include "rectangle.hpp"
#include <stdexcept>

polohov::Rectangle::Rectangle(const rectangle_t &rectangle):
  rectangle_(rectangle)
{
  if (rectangle_.width <= 0.0 || rectangle_.height <= 0.0)
  {
    throw std::invalid_argument("arguments must be positive");
  }
}

polohov::Shape *polohov::Rectangle::clone() const
{
  return new Rectangle(*this);
}

double polohov::Rectangle::getArea() const
{
  return rectangle_.width * rectangle_.height;
}

polohov::rectangle_t polohov::Rectangle::getFrameRect() const
{
  return rectangle_;
}

void polohov::Rectangle::move(const point_t &pos)
{
  rectangle_.pos = pos;
}

void polohov::Rectangle::move(double dx, double dy)
{
  move({rectangle_.pos.x + dx, rectangle_.pos.y + dy});
}

void polohov::Rectangle::scale(double factor)
{
  if (factor <= 0.0)
  {
    throw std::invalid_argument("factor must be positive");
  }

  rectangle_.width *= factor;
  rectangle_.height *= factor;
}
