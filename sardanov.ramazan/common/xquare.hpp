#ifndef XQUARE_HPP
#define XQUARE_HPP

#include "base-types.hpp"
#include "shape.hpp"

namespace sardanov
{
  class Xquare: public Shape
  {
  public:
    Xquare(const point_t& center, double side);
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t& pos) override;
    void move(double dx, double dy) override;
    void scaleUnsafely(double factor) override;
    Shape* clone() const override;
  private:
    point_t center_;
    double side_;
  };
}

#endif
