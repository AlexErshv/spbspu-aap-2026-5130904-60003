#ifndef DIAMOND_HPP
#define DIAMOND_HPP

#include "base-types.hpp"
#include "shape.hpp"

namespace ovsyannikov
{
  class Diamond: public Shape
  {
  public:
    Diamond(const point_t & pos, double horizontal, double vertical);
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t & pos) override;
    void move(double dx, double dy) override;

  protected:
    void scaleShape(double factor) override;

  private:
    point_t pos_;
    double horizontal_;
    double vertical_;
  };
}

#endif
