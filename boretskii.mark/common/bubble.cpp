#include "bubble.hpp"
#include <stdexcept>
#include <cmath>

namespace boretskii
{
  Bubble::Bubble(double radius, const point_t& geo_center, const point_t& real_center):
    radius_(radius),
    geo_center_(geo_center),
    real_center_(real_center)
  {
    if (radius_ <= 0)
    {
      throw std::invalid_argument("ERROR");
    }
  }

  double Bubble::getArea() const
  {
    return M_PI * radius_ * radius_;
  }

  rectangle_t Bubble::getFrameRect() const
  {
    return {2 * radius_, 2 * radius_, geo_center_};
  }

  void Bubble::move(const point_t& point)
  {
    const double dx = geo_center_.x - real_center_.x;
    const double dy = geo_center_.y - real_center_.y;
    real_center_ = point;
    geo_center_.x = point.x + dx;
    geo_center_.y = point.y + dy;
  }

  void Bubble::move(double dx, double dy)
  {
    real_center_.x += dx;
    real_center_.y += dy;
    geo_center_.x += dx;
    geo_center_.y += dy;
  }

  void Bubble::scale(double k)
  {
    if (k <= 0)
    {
      throw std::invalid_argument("ERROR");
    }
    radius_ *= k;
    geo_center_.x = real_center_.x + k * (geo_center_.x - real_center_.x);
    geo_center_.y = real_center_.y + k * (geo_center_.y - real_center_.y);
  }

  Shape* Bubble::clone() const
  {
    return new Bubble(*this);
  }
}
