#ifndef DIAMOND_HPP
#define DIAMOND_HPP
#include "shape.hpp"

namespace babushkina
{
  class Diamond: public Shape
  {
  public:
    Diamond(double d1, double d2, point_t center);
    Diamond* clone() const override;
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t& new_pos) override;
    void move(double dx, double dy) override;
    void scale(double factor) override;

  private:
    double d1_;
    double d2_;
    point_t center_;
  };
}
#endif
