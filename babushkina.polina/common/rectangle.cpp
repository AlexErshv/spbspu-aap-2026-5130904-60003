#include "rectangle.hpp"
#include <iostream>
#include <stdexcept>

namespace babushkina
{
  Rectangle::Rectangle(double width, double height, point_t pos):
    rect_{width, height, pos}
  {
    if (rect_.width <= 0 || rect_.height <= 0)
    {
      throw std::invalid_argument("Error: bad size");
    }
  }

  Rectangle* Rectangle::clone() const
  {
    return new Rectangle(*this);
  }

  double Rectangle::getArea() const
  {
    return rect_.width * rect_.height;
  }

  rectangle_t Rectangle::getFrameRect() const
  {
    return rect_;
  }

  void Rectangle::move(const point_t& new_pos)
  {
    rect_.pos = new_pos;
  }

  void Rectangle::move(double dx, double dy)
  {
    rect_.pos.x += dx;
    rect_.pos.y += dy;
  }

  void Rectangle::scale(double factor)
  {
    if (factor <= 0)
    {
      throw std::invalid_argument("Error: factor must be positive");
    }
    rect_.width *= factor;
    rect_.height *= factor;
  }
}
