#ifndef ELLIPSE_HPP
#define ELLIPSE_HPP
#include "shape.hpp"

namespace babushkina
{
  class Ellipse: public Shape
  {
  public:
    Ellipse(double r1, double r2, point_t center);
    Ellipse* clone() const override;
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t& new_pos) override;
    void move(double dx, double dy) override;
    void scale(double factor) override;

  private:
    double r1_;
    double r2_;
    point_t center_;
  };
}
#endif
