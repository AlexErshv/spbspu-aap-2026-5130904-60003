#ifndef RUBBER_HPP
#define RUBBER_HPP

#include "base-types.hpp"
#include "shape.hpp"

namespace somov
{
  class Rubber: public Shape
  {
  public:
    Rubber(double r1, double r2, point_t center, double dx, double dy);
    Shape *clone() const override;
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t &) override;
    void move(double, double) override;

  protected:
    void scaleUnsafely(double) override;

  private:
    double min_r_;
    double max_r_;
    point_t center_;
  };
}

#endif
