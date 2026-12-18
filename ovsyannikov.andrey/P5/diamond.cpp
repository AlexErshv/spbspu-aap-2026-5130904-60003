#include "diamond.hpp"
#include <stdexcept>
#include "base-types.hpp"

ovsyannikov::Diamond::Diamond(const point_t & pos, double horizontal, double vertical):
  pos_(pos),
  horizontal_(horizontal),
  vertical_(vertical)
{
  if ((horizontal_ <= 0.0) || (vertical_ <= 0.0))
  {
    throw std::invalid_argument("Diamond diagonals must be positive");
  }
}

double ovsyannikov::Diamond::getArea() const
{
  const double half = 0.5;
  return half * horizontal_ * vertical_;
}

ovsyannikov::rectangle_t ovsyannikov::Diamond::getFrameRect() const
{
  return {horizontal_, vertical_, pos_};
}

void ovsyannikov::Diamond::move(const point_t & pos)
{
  pos_ = pos;
}

void ovsyannikov::Diamond::move(double dx, double dy)
{
  move({pos_.x + dx, pos_.y + dy});
}

void ovsyannikov::Diamond::scaleShape(double factor)
{
  horizontal_ *= factor;
  vertical_ *= factor;
}
