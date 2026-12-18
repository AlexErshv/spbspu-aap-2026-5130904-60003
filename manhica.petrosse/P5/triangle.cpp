#include "triangle.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace manhica
{
  namespace
  {
    constexpr double TWO = 2.0;
    constexpr double THREE = 3.0;
  }

  Triangle::Triangle(const point_t &first, const point_t &second, const point_t &third):
    first_(first),
    second_(second),
    third_(third)
  {
    if (getArea() <= 0.0)
    {
      throw std::invalid_argument("Triangle must not be degenerate");
    }
  }

  point_t Triangle::getCenter() const
  {
    return {(first_.x + second_.x + third_.x) / THREE, (first_.y + second_.y + third_.y) / THREE};
  }

  double Triangle::getArea() const
  {
    return std::abs(
        (first_.x * (second_.y - third_.y) + second_.x * (third_.y - first_.y) + third_.x * (first_.y - second_.y))
        / TWO);
  }

  rectangle_t Triangle::getFrameRect() const
  {
    const double min_x = std::min({first_.x, second_.x, third_.x});
    const double max_x = std::max({first_.x, second_.x, third_.x});
    const double min_y = std::min({first_.y, second_.y, third_.y});
    const double max_y = std::max({first_.y, second_.y, third_.y});

    return {max_x - min_x, max_y - min_y, {(min_x + max_x) / TWO, (min_y + max_y) / TWO}};
  }

  void Triangle::move(const point_t &point)
  {
    const point_t center = getCenter();
    move(point.x - center.x, point.y - center.y);
  }

  void Triangle::move(double dx, double dy)
  {
    first_.x += dx;
    first_.y += dy;

    second_.x += dx;
    second_.y += dy;

    third_.x += dx;
    third_.y += dy;
  }

  void Triangle::scale(double factor)
  {
    if (factor <= 0.0)
    {
      throw std::invalid_argument("Scale factor must be positive");
    }

    const point_t center = getCenter();

    first_.x = center.x + (first_.x - center.x) * factor;
    first_.y = center.y + (first_.y - center.y) * factor;

    second_.x = center.x + (second_.x - center.x) * factor;
    second_.y = center.y + (second_.y - center.y) * factor;

    third_.x = center.x + (third_.x - center.x) * factor;
    third_.y = center.y + (third_.y - center.y) * factor;
  }
}
