#ifndef SHAPE_HPP
#define SHAPE_HPP

#include "base-types.hpp"

namespace ershov
{
  class Shape
  {
  public:
    virtual ~Shape() = default;
    virtual double getArea() const = 0;
    virtual rectangle_t getFrameRect() const = 0;
    virtual void move(const point_t& target) = 0;
    virtual void move(double dx, double dy) = 0;
    virtual void scale(double factor) = 0;
    virtual Shape* clone() const = 0;
  };

  class Rectangle: public Shape
  {
  public:
    Rectangle(const rectangle_t& rect);
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t& target) override;
    void move(double dx, double dy) override;
    void scale(double factor) override;
    Shape* clone() const override;

  private:
    rectangle_t rect_;
  };

  class Ellipse: public Shape
  {
  public:
    Ellipse(double rx, double ry, const point_t& center);
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t& target) override;
    void move(double dx, double dy) override;
    void scale(double factor) override;
    Shape* clone() const override;

  private:
    double rx_;
    double ry_;
    point_t center_;
  };

  class Bubble: public Shape
  {
  public:
    Bubble(double radius, const point_t& geom_center, const point_t& figure_center);
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t& target) override;
    void move(double dx, double dy) override;
    void scale(double factor) override;
    Shape* clone() const override;

  private:
    double radius_;
    point_t geom_center_;
    point_t figure_center_;
  };
}

#endif
