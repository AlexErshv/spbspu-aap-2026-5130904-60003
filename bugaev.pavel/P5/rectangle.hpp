#ifndef RECTANGLE_HPP
#define RECTANGLE_HPP

#include "shape.hpp"

namespace bugaev
{
  class Rectangle: public Shape
  {
  public:
    Rectangle(const point_t &center, double width, double height);

    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t &target) override;
    void move(double dx, double dy) override;

  protected:
    void scaleShape(double factor) override;

  private:
    point_t center_;
    double width_;
    double height_;
  };
}

#endif
