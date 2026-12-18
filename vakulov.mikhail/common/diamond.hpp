#ifndef DIAMOND_HPP
#define DIAMOND_HPP

#include "shape.hpp"

namespace vakulov
{
  class Diamond: public Shape
  {
  public:
    Diamond(const point_t& center, double horizontal_diagonal, double vertical_diagonal);
    Shape* clone() const override;
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t& pos) override;
    void move(double dx, double dy) override;

  private:
    void scaleShape(double mult) override;

    point_t center_;
    double horizontal_diagonal_;
    double vertical_diagonal_;
  };
}

#endif
