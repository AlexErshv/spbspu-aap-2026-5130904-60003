#include "shape.hpp"
#include <stdexcept>

namespace ershov
{
  constexpr double PI = 3.14159265358979323846;
  constexpr double DIAMETER_MULTIPLIER = 2.0;

  Rectangle::Rectangle(const rectangle_t& rect):
    rect_(rect)
  {
    if (rect_.width <= 0.0 || rect_.height <= 0.0)
    {
      throw std::invalid_argument("Sides must be > 0");
    }
  }

  double Rectangle::getArea() const
  {
    return rect_.width * rect_.height;
  }

  rectangle_t Rectangle::getFrameRect() const
  {
    return rect_;
  }

  void Rectangle::move(const point_t& target)
  {
    rect_.pos = target;
  }

  void Rectangle::move(double dx, double dy)
  {
    rect_.pos.x += dx;
    rect_.pos.y += dy;
  }

  void Rectangle::scale(double factor)
  {
    if (factor <= 0.0)
    {
      throw std::invalid_argument("Scale factor must be positive");
    }
    rect_.width *= factor;
    rect_.height *= factor;
  }

  Shape* Rectangle::clone() const
  {
    return new Rectangle(*this);
  }

  Ellipse::Ellipse(double rx, double ry, const point_t& center):
    rx_(rx),
    ry_(ry),
    center_(center)
  {
    if (rx_ <= 0.0 || ry_ <= 0.0)
    {
      throw std::invalid_argument("Ellipse radii must be > 0");
    }
  }

  double Ellipse::getArea() const
  {
    return PI * rx_ * ry_;
  }

  rectangle_t Ellipse::getFrameRect() const
  {
    return {DIAMETER_MULTIPLIER * rx_, DIAMETER_MULTIPLIER * ry_, center_};
  }

  void Ellipse::move(const point_t& target)
  {
    center_ = target;
  }

  void Ellipse::move(double dx, double dy)
  {
    center_.x += dx;
    center_.y += dy;
  }

  void Ellipse::scale(double factor)
  {
    if (factor <= 0.0)
    {
      throw std::invalid_argument("Scale factor must be positive");
    }
    rx_ *= factor;
    ry_ *= factor;
  }

  Shape* Ellipse::clone() const
  {
    return new Ellipse(*this);
  }

  Bubble::Bubble(double radius, const point_t& geom_center, const point_t& figure_center):
    radius_(radius),
    geom_center_(geom_center),
    figure_center_(figure_center)
  {
    if (radius_ <= 0.0)
    {
      throw std::invalid_argument("Circle radius must be > 0");
    }
    const double dx = geom_center_.x - figure_center_.x;
    const double dy = geom_center_.y - figure_center_.y;
    const double dist_sq = dx * dx + dy * dy;

    if (dist_sq == 0.0 || dist_sq >= radius_ * radius_)
    {
      throw std::invalid_argument("Figure center must lie strictly inside the circle and not equal its center");
    }
  }

  double Bubble::getArea() const
  {
    return PI * radius_ * radius_;
  }

  rectangle_t Bubble::getFrameRect() const
  {
    return {DIAMETER_MULTIPLIER * radius_, DIAMETER_MULTIPLIER * radius_, geom_center_};
  }

  void Bubble::move(const point_t& target)
  {
    const double dx = target.x - figure_center_.x;
    const double dy = target.y - figure_center_.y;
    figure_center_ = target;
    geom_center_.x += dx;
    geom_center_.y += dy;
  }

  void Bubble::move(double dx, double dy)
  {
    figure_center_.x += dx;
    figure_center_.y += dy;
    geom_center_.x += dx;
    geom_center_.y += dy;
  }

  void Bubble::scale(double factor)
  {
    if (factor <= 0.0)
    {
      throw std::invalid_argument("Scale factor must be positive");
    }
    const double dx = geom_center_.x - figure_center_.x;
    const double dy = geom_center_.y - figure_center_.y;

    radius_ *= factor;
    geom_center_.x = figure_center_.x + dx * factor;
    geom_center_.y = figure_center_.y + dy * factor;
  }

  Shape* Bubble::clone() const
  {
    return new Bubble(*this);
  }
}
