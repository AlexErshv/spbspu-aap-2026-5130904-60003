#ifndef SHAPE_HPP
#define SHAPE_HPP
#include "base-types.hpp"
#include <stdexcept>

namespace zhukovskaya
{
  class Shape
  {
  public:
    virtual ~Shape() = default;
    virtual double getArea() const = 0;
    virtual rectangle_t getFrameRect() const = 0;
    virtual void move(const point_t& new_place) = 0;
    virtual void move(double dx, double dy) = 0;
    void scale(double ratio)
    {
      if (ratio <= 0.0)
      {
        throw std::invalid_argument("Ratio must be >0");
      }
      scaleUnsafely(ratio);
    }

    virtual Shape* copy() const = 0;
  protected:
    virtual void scaleUnsafely(double ratio) = 0;
  };
}
#endif
