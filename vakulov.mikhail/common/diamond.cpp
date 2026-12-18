#include "diamond.hpp"

#include <stdexcept>

vakulov::Diamond::Diamond(const point_t& center, const double horizontal_diagonal, const double vertical_diagonal):
  center_(center),
  horizontal_diagonal_(horizontal_diagonal),
  vertical_diagonal_(vertical_diagonal)
{
  if ((horizontal_diagonal <= 0.0) || (vertical_diagonal <= 0.0))
  {
    throw std::invalid_argument("inv diamond diagonals");
  }
}

vakulov::Shape* vakulov::Diamond::clone() const
{
  return new Diamond(*this);
}

double vakulov::Diamond::getArea() const
{
  const double half = 0.5;
  return horizontal_diagonal_ * vertical_diagonal_ * half;
}

vakulov::rectangle_t vakulov::Diamond::getFrameRect() const
{
  return {horizontal_diagonal_, vertical_diagonal_, center_};
}

void vakulov::Diamond::move(const point_t& pos)
{
  center_ = pos;
}

void vakulov::Diamond::move(const double dx, const double dy)
{
  move({center_.x + dx, center_.y + dy});
}

void vakulov::Diamond::scaleShape(const double mult)
{
  horizontal_diagonal_ *= mult;
  vertical_diagonal_ *= mult;
}
