#include "rectangle.hpp"

#include <stdexcept>

andreikovets::Rectangle::Rectangle(double width, double height, const point_t& pos):
  width_(width),
  height_(height),
  pos_(pos)
{
  if ((width_ <= 0.0) || (height_ <= 0.0))
  {
    throw std::invalid_argument("Rectangle sizes must be positive");
  }
}

double andreikovets::Rectangle::getArea() const
{
  return width_ * height_;
}

andreikovets::rectangle_t andreikovets::Rectangle::getFrameRect() const
{
  return {width_, height_, pos_};
}

void andreikovets::Rectangle::move(const point_t& new_pos)
{
  pos_ = new_pos;
}

void andreikovets::Rectangle::move(double add_x, double add_y)
{
  pos_.x += add_x;
  pos_.y += add_y;
}

void andreikovets::Rectangle::scaleShape(double factor)
{
  width_ *= factor;
  height_ *= factor;
}

andreikovets::Shape* andreikovets::Rectangle::copy() const
{
  return new Rectangle(*this);
}
