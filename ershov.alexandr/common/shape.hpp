#ifndef SHAPE_HPP
#define SHAPE_HPP

#include "base-types.hpp"

namespace ershov
{
  class Shape
  {
  public:
    virtual ~Shape() = default;
    virtual Shape* clone() const = 0;
    virtual double getArea() const = 0;
    virtual rectangle_t getFrameRect() const = 0;
    virtual void move(const point_t& target) = 0;
    virtual void move(double dx, double dy) = 0;
    void scale(double factor);

  private:
    virtual void scaleUnsafely(double factor) = 0;
  };

  class Rectangle: public Shape
  {
  public:
    Rectangle(const rectangle_t& rect);
    Shape* clone() const override;
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t& target) override;
    void move(double dx, double dy) override;

  private:
    rectangle_t rect_;
    void scaleUnsafely(double factor) override;
  };

  class Ellipse: public Shape
  {
  public:
    Ellipse(double rx, double ry, const point_t& center);
    Shape* clone() const override;
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t& target) override;
    void move(double dx, double dy) override;

  private:
    double rx_;
    double ry_;
    point_t center_;
    void scaleUnsafely(double factor) override;
  };

  class Bubble: public Shape
  {
  public:
    Bubble(double radius, const point_t& geom_center, const point_t& figure_center);
    Shape* clone() const override;
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t& target) override;
    void move(double dx, double dy) override;

  private:
    double radius_;
    point_t geom_center_;
    point_t figure_center_;
    void scaleUnsafely(double factor) override;
  };
}

#endif

