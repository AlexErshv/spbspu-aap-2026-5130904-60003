#ifndef XQUARE_HPP
#define XQUARE_HPP

#include "shape.hpp"

namespace erarslan {
  class Xquare: public Shape {
  public:
    Xquare(const point_t& center, double side);
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t& point) override;
    void move(double dx, double dy) override;
    void scale(double coefficient) override;

  private:
    point_t center_;
    double side_;
  };
}

#endif
