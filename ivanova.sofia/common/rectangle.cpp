#include "rectangle.hpp"
#include <stdexcept>

namespace ivanova
{
  Rectangle::Rectangle(double width, double height, const point_t& pos):
    width_(width),
    height_(height),
    pos_(pos)
  {
    if (width_ <= 0.0 || height_ <= 0.0)
    {
      throw std::invalid_argument("Invalid rectangle parametrs");
    }
  }

  double Rectangle::getArea() const
  {
    return width_ * height_;
  }

  rectangle_t Rectangle::getFrameRect() const
  {
    return {width_, height_, pos_};
  }

  void Rectangle::move(const point_t& new_pos)
  {
    pos_ = new_pos;
  }

  void Rectangle::move(double delta_x, double delta_y)
  {
    pos_.x += delta_x;
    pos_.y += delta_y;
  }

  void Rectangle::scale(double factor)
  {
    if (factor <= 0.0)
    {
      throw std::invalid_argument("Scale factor must be positive");
    }
    width_ *= factor;
    height_ *= factor;
  }

  Shape* Rectangle::clone() const
  {
    return new Rectangle(*this);
  }
}
