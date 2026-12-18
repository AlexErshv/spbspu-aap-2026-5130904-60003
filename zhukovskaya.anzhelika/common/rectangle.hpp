#ifndef RECTANGLE_HPP
#define RECTANGLE_HPP
#include "shape.hpp"
namespace zhukovskaya
{
  class Rectangle: public Shape
  {
  private:
    rectangle_t rect_;

  public:
    Rectangle(double width, double height, const point_t& center);

    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(double dx, double dy) override;
    void move(const point_t& new_place) override;
    Shape* copy() const override;
  protected:
    void scaleUnsafely(double ratio) override;
  };
}
#endif
