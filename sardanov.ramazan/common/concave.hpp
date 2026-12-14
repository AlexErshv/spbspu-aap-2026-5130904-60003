#ifndef CONCAVE_HPP
#define CONCAVE_HPP

#include "shape.hpp"
#include "base-types.hpp"

namespace sardanov
{
  class Concave: public Shape
  {
  public:
    Concave(const point_t& a, const point_t& b, const point_t& c, const point_t& center);
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t& pos) override;
    void move(double dx, double dy) override;
    void scaleUnsafely(double factor) override;
    Shape* clone() const override;
  private:
    point_t a_;
    point_t b_;
    point_t c_;
    point_t center_;
  };
}

#endif
