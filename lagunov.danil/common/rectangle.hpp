#ifndef RECTANGLE_HPP
#define RECTANGLE_HPP

#include "shape.hpp"

namespace lagunov
{
  class Rectangle: public Shape
  {
  public:
    Rectangle(double width, double height, const point_t& center);
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t& new_pos) override;
    void move(double dx, double dy) override;
    Shape* clone() const override;

  protected:
    void scaleUnsafely(double ratio) override;

  private:
    rectangle_t rect_;
  };
}

#endif
