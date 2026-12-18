#ifndef DIAMOND_HPP
#define DIAMOND_HPP

#include "shape.hpp"

namespace kovalenko {
  class Diamond: public Shape {
  public:
    Diamond(const point_t& center, double horizontal_diagonal, double vertical_diagonal);

    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t& new_pos) override;
    void move(double dx, double dy) override;
    Shape* clone() const override;

  private:
    void doScale(double factor) override;
    point_t pos_;
    double horizontal_diagonal_;
    double vertical_diagonal_;
  };
}

#endif
