#ifndef SQUARE_HPP
#define SQUARE_HPP

#include "shape.hpp"

namespace andreikovets
{
  class Square: public Shape
  {
  public:
    Square(double size, const point_t& pos);
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t& new_pos) override;
    void move(double add_x, double add_y) override;
    Shape* copy() const override;

  protected:
    void scaleShape(double factor) override;

  private:
    double size_;
    point_t pos_;
  };
}

#endif
