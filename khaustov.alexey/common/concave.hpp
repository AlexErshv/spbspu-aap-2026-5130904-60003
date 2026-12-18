#ifndef CONCAVE_HPP
#define CONCAVE_HPP

#include <cstddef>

#include "base-types.hpp"
#include "shape.hpp"

namespace khaustov
{
  class Concave: public Shape
  {
  public:
    Concave(const point_t& p1, const point_t& p2, const point_t& p3, const point_t& p4);

    double getArea() const override;
    rectangle_t getFrameRect() const override;
    point_t getCenter() const;

    void move(const point_t& point) override;
    void move(double dx, double dy) override;
    void scale(double factor) override;

    Shape* clone() const override;

  private:
    static const size_t pointsCount = 4;
    point_t points_[pointsCount];
  };
}

#endif
