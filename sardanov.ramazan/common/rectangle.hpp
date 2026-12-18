#ifndef RECTANGLE_HPP
#define RECTANGLE_HPP

#include "shape.hpp"
#include "base-types.hpp"

namespace sardanov
{
  class Rectangle: public Shape
  {
  public:
    Rectangle(const point_t& center, double width, double height);

    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t& pos) override;
    void move(double dx, double dy) override;
    void scaleUnsafely(double factor) override;
    Shape* clone() const override;

  private:
    rectangle_t rect_;
  };
}
#endif
