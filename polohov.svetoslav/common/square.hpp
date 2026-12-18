#ifndef SQUARE_HPP
#define SQUARE_HPP

#include "rectangle.hpp"

namespace polohov
{
  class Square: public Rectangle
  {
  public:
    Square(const point_t &pos, double side):
      Rectangle(rectangle_t{side, side, pos})
    {}
    Shape *clone() const override
    {
      return new Square(*this);
    };
  };
}

#endif
