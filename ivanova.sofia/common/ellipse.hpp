#ifndef ELLIPSE_HPP
#define ELLIPSE_HPP

#include "shape.hpp"

namespace ivanova
{
  class Ellipse: public Shape
  {
  private:
    point_t pos_;
    double r1_;
    double r2_;

  public:
    Ellipse(double r1, double r2, point_t center);

    double getArea() const override;

    rectangle_t getFrameRect() const override;

    void move(const point_t& new_pos) override;

    void move(double delta_x, double delta_y) override;

    void scale(double factor) override;

    Shape* clone() const override;
  };
}

#endif
