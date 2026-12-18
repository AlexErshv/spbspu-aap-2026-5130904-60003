#include "diamond.hpp"

#include <stdexcept>

namespace kovalenko {
  namespace {
    const double area_factor = 0.5;
  }
}

kovalenko::Diamond::Diamond(const point_t& center, double horizontal_diagonal, double vertical_diagonal):
  pos_(center),
  horizontal_diagonal_(horizontal_diagonal),
  vertical_diagonal_(vertical_diagonal)
{
  if ((horizontal_diagonal_ <= 0.0) || (vertical_diagonal_ <= 0.0)) {
    throw std::invalid_argument("Diamond diagonals must be positive");
  }
}

double kovalenko::Diamond::getArea() const
{
  return horizontal_diagonal_ * vertical_diagonal_ * area_factor;
}

kovalenko::rectangle_t kovalenko::Diamond::getFrameRect() const
{
  return {horizontal_diagonal_, vertical_diagonal_, pos_};
}

void kovalenko::Diamond::move(const point_t& new_pos)
{
  pos_ = new_pos;
}

void kovalenko::Diamond::move(double dx, double dy)
{
  pos_.x += dx;
  pos_.y += dy;
}

kovalenko::Shape* kovalenko::Diamond::clone() const
{
  return new Diamond(*this);
}

void kovalenko::Diamond::doScale(double factor)
{
  horizontal_diagonal_ *= factor;
  vertical_diagonal_ *= factor;
}
