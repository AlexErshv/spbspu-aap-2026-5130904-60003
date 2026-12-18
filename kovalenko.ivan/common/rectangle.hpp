#ifndef RECTANGLE_HPP
#define RECTANGLE_HPP

#include "shape.hpp"

namespace kovalenko {
  class Rectangle: public Shape {
  public:
    Rectangle(const point_t& center, double width, double height);

    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t& new_pos) override;
    void move(double dx, double dy) override;
    Shape* clone() const override;

  private:
    void doScale(double factor) override;
    point_t pos_;
    double width_;
    double height_;
  };
}

#endif
