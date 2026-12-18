#ifndef TRIANGLE_HPP
#define TRIANGLE_HPP

#include "base-types.hpp"
#include "shape.hpp"

namespace somov
{
  class Triangle: public Shape
  {
  public:
    Triangle(point_t a, point_t b, point_t c);
    Shape *clone() const override;
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t &) override;
    void move(double, double) override;

  protected:
    void scaleUnsafely(double) override;

  private:
    point_t a_;
    point_t b_;
    point_t c_;
  };
}

#endif
