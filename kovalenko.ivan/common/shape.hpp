#ifndef SHAPE_HPP
#define SHAPE_HPP

#include "base-types.hpp"

#include <stdexcept>

namespace kovalenko {
  class Shape {
  public:
    virtual ~Shape() = default;

    virtual double getArea() const = 0;
    virtual rectangle_t getFrameRect() const = 0;
    virtual void move(const point_t& new_pos) = 0;
    virtual void move(double dx, double dy) = 0;
    virtual Shape* clone() const = 0;
    void scale(double factor)
    {
      if (factor <= 0.0) {
        throw std::invalid_argument("Error: factor must be positive");
      }
      doScale(factor);
    }
  private:
    virtual void doScale(double factor) = 0;
  };
}

#endif
