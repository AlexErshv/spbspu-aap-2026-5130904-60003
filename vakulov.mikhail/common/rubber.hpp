#ifndef RUBBER_HPP
#define RUBBER_HPP

#include "shape.hpp"

namespace vakulov
{
  class Rubber: public Shape
  {
  public:
    Rubber(const point_t& outer_center, double outer_radius, const point_t& inner_center, double inner_radius);
    Shape* clone() const override;
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t& pos) override;
    void move(double dx, double dy) override;

  private:
    void scaleShape(double mult) override;

    point_t inner_center_;
    point_t outer_offset_;
    double outer_radius_;
    double inner_radius_;
  };
}

#endif
