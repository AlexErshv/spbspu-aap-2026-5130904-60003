#include "complexquad.hpp"
#include "base-types.hpp"
#include <cstddef>
#include <stdexcept>
#include <cmath>

namespace venediktov
{
  constexpr double two = 2.0;
  constexpr std::size_t c_index = 2;
  constexpr std::size_t d_index = 3;

  double cross(const point_t& pos1, const point_t& pos2)
  {
    return pos1.x * pos2.y - pos1.y * pos2.x;
  }
  double triangleArea(const point_t& p1, const point_t& p2, const point_t& p3)
  {
    const point_t v1 = {p2.x - p1.x, p2.y - p1.y};
    const point_t v2 = {p3.x - p1.x, p3.y - p1.y};
    return std::fabs(cross(v1, v2) / two);
  }
  point_t findCenter(const point_t& a, const point_t& b, const point_t& c, const point_t& d)
  {
    point_t r, s;
    r.x = b.x - a.x;
    r.y = b.y - a.y;
    s.x = d.x - c.x;
    s.y = d.y - c.y;

    const double rs = cross(r, s);

    if (rs == 0.0)
    {
      throw std::invalid_argument("Sides are parallel");
    }

    const double t = (cross(c, s) - cross(a, s)) / rs;
    const double u = (cross(a, r) - cross(c, r)) / (-1.0 * rs);

    if ((t <= 0.0 || t >= 1.0) || (u <= 0.0 || u >= 1.0))
    {
      throw std::invalid_argument("Sides dont intersect");
    }

    point_t result;

    result.x = a.x + t * r.x;
    result.y = a.y + t * r.y;

    return result;
  }
  ComplexQuad::ComplexQuad(const point_t& a, const point_t& b, const point_t& c, const point_t& d)
  {
    center_ = findCenter(a, b, c, d);
    points_[0] = a;
    points_[1] = b;
    points_[c_index] = c;
    points_[d_index] = d;
  }
  double ComplexQuad::getArea() const
  {
    const double s1 = triangleArea(center_, points_[0], points_[d_index]);
    const double s2 = triangleArea(center_, points_[1], points_[c_index]);
    return s1 + s2;
  }
  rectangle_t ComplexQuad::getFrameRect() const
  {
    double min_x = points_[0].x;
    double max_x = points_[0].x;
    double min_y = points_[0].y;
    double max_y = points_[0].y;

    for (std::size_t i = 1; i < size; i++)
    {
      if (points_[i].x < min_x)
      {
        min_x = points_[i].x;
      }
      if (points_[i].x > max_x)
      {
        max_x = points_[i].x;
      }
      if (points_[i].y < min_y)
      {
        min_y = points_[i].y;
      }
      if (points_[i].y > max_y)
      {
        max_y = points_[i].y;
      }
    }
    const double width = max_x - min_x;
    const double height = max_y - min_y;
    const point_t center = {min_x + width / two, min_y + height / two};
    return {width, height, center};
  }
  void ComplexQuad::move(const point_t& new_pos)
  {
    const double dx = new_pos.x - center_.x;
    const double dy = new_pos.y - center_.y;
    for (std::size_t i = 0; i < size; i++)
    {
      points_[i].x += dx;
      points_[i].y += dy;
    }
    center_ = new_pos;
  }
  void ComplexQuad::move(double dx, double dy)
  {
    center_.x += dx;
    center_.y += dy;
    for (std::size_t i = 0; i < size; i++)
    {
      points_[i].x += dx;
      points_[i].y += dy;
    }
  }
  void ComplexQuad::scale(double factor)
  {
    if (factor <= 0.0)
    {
      throw std::invalid_argument("Factor must be > 0");
    }
    for (std::size_t i = 0; i < size; i++)
    {
      points_[i].x = center_.x + (points_[i].x - center_.x) * factor;
      points_[i].y = center_.y + (points_[i].y - center_.y) * factor;
    }
  }
}
