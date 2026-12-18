#ifndef ELLIPSE_HPP
#define ELLIPSE_HPP

#include "shape.hpp"

namespace polohov
{
  class Ellipse: public Shape
  {
  public:
    Ellipse(const point_t &pos, double rad_x, double rad_y);
    Shape *clone() const override;
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t &pos) override;
    void move(double dx, double dy) override;
    void scale(double factor) override;

  private:
    point_t pos_;
    double rad_x_;
    double rad_y_;
  };
}

#endif
