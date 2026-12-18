#include "square.hpp"

#include <stdexcept>

andreikovets::Square::Square(double size, const point_t& pos):
  size_(size),
  pos_(pos)
{
  if (size_ <= 0.0)
  {
    throw std::invalid_argument("Square size must be positive");
  }
}

double andreikovets::Square::getArea() const
{
  return size_ * size_;
}

andreikovets::rectangle_t andreikovets::Square::getFrameRect() const
{
  return {size_, size_, pos_};
}

void andreikovets::Square::move(const point_t& new_pos)
{
  pos_ = new_pos;
}

void andreikovets::Square::move(double add_x, double add_y)
{
  pos_.x += add_x;
  pos_.y += add_y;
}

void andreikovets::Square::scaleShape(double factor)
{
  size_ *= factor;
}

andreikovets::Shape* andreikovets::Square::copy() const
{
  return new Square(*this);
}
