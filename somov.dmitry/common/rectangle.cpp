#include "rectangle.hpp"
#include <stdexcept>

namespace somov
{
  Rectangle::Rectangle(double width, double height, point_t pos):
    width_(width),
    height_(height),
    center_(pos)
  {
    if ((width_ <= 0) || (height_ <= 0))
    {
      throw std::invalid_argument("ERROR: Incorrect sizes of rectangle!\n");
    }
  }

  Shape* Rectangle::clone() const
  {
    return new Rectangle(*this);
  }

  double Rectangle::getArea() const
  {
    return width_ * height_;
  }

  rectangle_t Rectangle::getFrameRect() const
  {
    return {width_, height_, {center_.x, center_.y}};
  }

  void Rectangle::move(const point_t& new_pos)
  {
    center_ = new_pos;
  }

  void Rectangle::move(double dx, double dy)
  {
    center_.x += dx;
    center_.y += dy;
  }

  void Rectangle::scaleUnsafely(double factor)
  {
    width_ = width_ * factor;
    height_ = height_ * factor;
  }
}
