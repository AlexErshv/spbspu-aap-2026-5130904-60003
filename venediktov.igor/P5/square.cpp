#include "square.hpp"
#include "base-types.hpp"
#include <stdexcept>

namespace venediktov
{
  Square::Square(const point_t& center, double length):
    center_(center),
    length_(length)
  {
    if (length <= 0.0)
    {
      throw std::invalid_argument("Length must be positive");
    }
  }

  double Square::getArea() const
  {
    return length_ * length_;
  }

  rectangle_t Square::getFrameRect() const
  {
    return {length_, length_, center_};
  }

  void Square::move(const point_t& new_pos)
  {
    center_ = new_pos;
  }

  void Square::move(double dx, double dy)
  {
    center_.x += dx;
    center_.y += dy;
  }

  void Square::scale(double factor)
  {
    if (factor <= 0.0)
    {
      throw std::invalid_argument("Factor must be positive");
    }
    length_ *= factor;
  }
}
