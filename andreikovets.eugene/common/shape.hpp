#ifndef SHAPE_HPP
#define SHAPE_HPP

#include "base-types.hpp"

namespace andreikovets
{
  class Shape
  {
  public:
    virtual ~Shape() = default;
    virtual double getArea() const = 0;
    virtual rectangle_t getFrameRect() const = 0;
    virtual void move(const point_t& new_pos) = 0;
    virtual void move(double add_x, double add_y) = 0;
    void scale(double factor);
    virtual Shape* copy() const = 0;

  protected:
    virtual void scaleShape(double factor) = 0;
  };
}

#endif
