#ifndef BUBBLE_HPP
#define BUBBLE_HPP
#include "shape.hpp"

namespace boretskii
{
  class Bubble: public Shape
  {
  public:
    Bubble(double radius, const point_t& geo_center, const point_t& real_center);
    ~Bubble() override = default;
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t& point) override;
    void move(double dx, double dy) override;
    void scale(double k) override;
    Shape* clone() const override;

  private:
    double radius_;
    point_t geo_center_;
    point_t real_center_;
  };
}

#endif
