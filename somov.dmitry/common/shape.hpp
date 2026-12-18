#ifndef SHAPE_HPP
#define SHAPE_HPP

#include <stdexcept>
#include "base-types.hpp"

namespace somov
{
  class Shape
  {
  public:
    virtual Shape *clone() const = 0;
    virtual double getArea() const = 0;
    virtual rectangle_t getFrameRect() const = 0;
    virtual void move(const point_t &) = 0;
    virtual void move(double, double) = 0;
    void scale(double factor)
    {
      if (factor <= 0)
      {
        throw std::invalid_argument("ERROR: Incorrect factor!");
      }
      scaleUnsafely(factor);
    }
    virtual ~Shape() = default;

  protected:
    virtual void scaleUnsafely(double) = 0;
  };
}

#endif
