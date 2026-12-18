#ifndef SHAPE_HPP
#define SHAPE_HPP

#include "base-types.hpp"

namespace vakulov
{
  class Shape
  {
  public:
    virtual ~Shape() = default;
    virtual Shape* clone() const = 0;
    virtual double getArea() const = 0;
    virtual rectangle_t getFrameRect() const = 0;
    virtual void move(const point_t& pos) = 0;
    virtual void move(double dx, double dy) = 0;
    void scale(double mult);

  protected:
    virtual void scaleShape(double mult) = 0;
  };
}

#endif
