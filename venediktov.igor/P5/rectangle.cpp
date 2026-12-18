#include "rectangle.hpp"
#include "base-types.hpp"
#include <stdexcept>

namespace venediktov
{
  Rectangle::Rectangle(const point_t& center, double width, double height):
    center_(center),
    width_(width),
    height_(height)
  {
    if (width <= 0.0 || height <= 0.0)
    {
      throw std::invalid_argument("Width and Height cannot be < 0");
    }
  }

  double Rectangle::getArea() const
  {
    return width_ * height_;
  }

  rectangle_t Rectangle::getFrameRect() const
  {
    return {width_, height_, center_};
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

  void Rectangle::scale(double factor)
  {
    if (factor <= 0)
    {
      throw std::invalid_argument("Factor must be positive");
    }

    width_ *= factor;
    height_ *= factor;
  }
}
