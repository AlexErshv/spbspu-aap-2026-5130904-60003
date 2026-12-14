#include "concave.hpp"

#include <algorithm>
#include <stdexcept>
#include <cmath>

namespace sardanov
{
  namespace
  {
    const double koef = 0.5;

    double getCross(const point_t& origin, const point_t& a, const point_t& b)
    {
      return (a.x - origin.x) * (b.y - origin.y) - (a.y - origin.y) * (b.x - origin.x);
    }

    point_t scalePoint(const point_t& point, const point_t& base, double factor)
    {
      return {base.x + ((point.x - base.x) * factor), base.y + ((point.y - base.y) * factor)};
    }
  }
}

sardanov::Concave::Concave(const point_t& a, const point_t& b, const point_t& c, const point_t& center)
{
  a_ = a;
  b_ = b;
  c_ = c;
  center_ = center;
  const double ab = getCross(a, b, center);
  const double bc = getCross(b, c, center);
  const double ca = getCross(c, a, center);
  if (!(((ab * bc) > 0.0) && ((bc * ca) > 0.0)))
  {
    throw std::invalid_argument("Concave point must be inside the abc triangle zone");
  }
}

double sardanov::Concave::getArea() const
{
  const double ab = (a_.x * b_.y) - (b_.x * a_.y);
  const double bc = (b_.x * c_.y) - (c_.x * b_.y);
  const double cd = (c_.x * center_.y) - (center_.x * c_.y);
  const double da = (center_.x * a_.y) - (a_.x * center_.y);
  return std::abs(ab + bc + cd + da) * koef;
}

sardanov::rectangle_t sardanov::Concave::getFrameRect() const
{
  const double l = std::min({a_.x, b_.x, c_.x});
  const double r = std::max({a_.x, b_.x, c_.x});
  const double dw = std::min({a_.y, b_.y, c_.y});
  const double up = std::max({a_.y, b_.y, c_.y});

  return {r - l, up - dw, {(l + r) * koef, (dw + up) * koef}};
}

void sardanov::Concave::move(const point_t& pos)
{
  move(pos.x - center_.x, pos.y - center_.y);
}
void sardanov::Concave::move(double dx, double dy)
{
  a_.x += dx;
  b_.x += dx;
  c_.x += dx;
  center_.x += dx;
  a_.y += dy;
  b_.y += dy;
  c_.y += dy;
  center_.y += dy;
}

void sardanov::Concave::scaleUnsafely(double factor)
{
  a_ = scalePoint(a_, center_, factor);
  b_ = scalePoint(b_, center_, factor);
  c_ = scalePoint(c_, center_, factor);
}

sardanov::Shape* sardanov::Concave::clone() const
{
  return new Concave(*this);
}
