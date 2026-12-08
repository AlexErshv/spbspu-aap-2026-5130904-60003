#ifndef SHAPE_HPP
#define SHAPE_HPP

#include <stdexcept>
#include "base-types.hpp"

constexpr double PI = 3.14159;

class Shape
{
public:
  virtual ~Shape() = default;
  virtual double getArea() const = 0;
  virtual rectangle_t getFrameRect() const = 0;
  virtual void move(const point_t& target) = 0;
  virtual void move(double dx, double dy) = 0;
  virtual void scale(double factor) = 0;
};

class Rectangle : public Shape
{
private:
  rectangle_t rect_;

public:
  Rectangle(const rectangle_t& rect) : rect_(rect)
  {
    if (rect_.width <= 0.0 || rect_.height <= 0.0) {
      throw std::invalid_argument("Sides must be > 0");
    }
  }

  double getArea() const override
  {
    return rect_.width * rect_.height;
  }

  rectangle_t getFrameRect() const override
  {
    return rect_;
  }

  void move(const point_t& target) override
  {
    rect_.pos = target;
  }

  void move(double dx, double dy) override
  {
    rect_.pos.x += dx;
    rect_.pos.y += dy;
  }

  void scale(double factor) override
  {
    if (factor <= 0.0) {
      throw std::invalid_argument("Scale factor must be positive");
    }
    rect_.width *= factor;
    rect_.height *= factor;
  }
};

class Ellipse : public Shape
{
private:
  double rx_;
  double ry_;
  point_t center_;

public:
  Ellipse(double rx, double ry, const point_t& center) :
    rx_(rx),
    ry_(ry),
    center_(center)
  {
    if (rx_ <= 0.0 || ry_ <= 0.0) {
      throw std::invalid_argument("Ellipse radii must be > 0");
    }
  }

  double getArea() const override
  {
    return PI * rx_ * ry_;
  }

  rectangle_t getFrameRect() const override
  {
    return { 2.0 * rx_, 2.0 * ry_, center_ };
  }

  void move(const point_t& target) override
  {
    center_ = target;
  }

  void move(double dx, double dy) override
  {
    center_.x += dx;
    center_.y += dy;
  }

  void scale(double factor) override
  {
    if (factor <= 0.0) {
      throw std::invalid_argument("Scale factor must be positive");
    }
    rx_ *= factor;
    ry_ *= factor;
  }
};

class Bubble : public Shape
{
private:
  double radius_;
  point_t geomCenter_;
  point_t figureCenter_;

public:
  Bubble(double radius, const point_t& geomCenter, const point_t& figureCenter) :
    radius_(radius),
    geomCenter_(geomCenter),
    figureCenter_(figureCenter)
  {
    if (radius_ <= 0.0) {
      throw std::invalid_argument("Circle radius must be > 0");
    }
    double dx = geomCenter_.x - figureCenter_.x;
    double dy = geomCenter_.y - figureCenter_.y;
    double distSq = dx * dx + dy * dy;

    if (distSq == 0.0 || distSq >= radius_ * radius_) {
      throw std::invalid_argument("Figure center must lie strictly inside the circle and not equal its center");
    }
  }

  double getArea() const override
  {
    return PI * radius_ * radius_;
  }

  rectangle_t getFrameRect() const override
  {
    return { 2.0 * radius_, 2.0 * radius_, geomCenter_ };
  }

  void move(const point_t& target) override
  {
    double dx = target.x - figureCenter_.x;
    double dy = target.y - figureCenter_.y;
    figureCenter_ = target;
    geomCenter_.x += dx;
    geomCenter_.y += dy;
  }

  void move(double dx, double dy) override
  {
    figureCenter_.x += dx;
    figureCenter_.y += dy;
    geomCenter_.x += dx;
    geomCenter_.y += dy;
  }

  void scale(double factor) override
  {
    if (factor <= 0.0) {
      throw std::invalid_argument("Scale factor must be positive");
    }
    double dx = geomCenter_.x - figureCenter_.x;
    double dy = geomCenter_.y - figureCenter_.y;

    radius_ *= factor;
    geomCenter_.x = figureCenter_.x + dx * factor;
    geomCenter_.y = figureCenter_.y + dy * factor;
  }
};

#endif
