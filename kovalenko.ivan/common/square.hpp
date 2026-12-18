#ifndef SQUARE_HPP
#define SQUARE_HPP

#include "shape.hpp"

namespace kovalenko {
  class Square: public Shape {
  public:
    Square(const point_t& center, double side);

    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t& new_pos) override;
    void move(double dx, double dy) override;
    Shape* clone() const override;

  private:
    void doScale(double factor) override;
    point_t pos_;
    double side_;
  };
}

#endif
