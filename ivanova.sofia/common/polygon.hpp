#ifndef POLYGON_HPP
#define POLYGON_HPP
#include <cstddef>
#include "shape.hpp"

namespace ivanova
{
  class Polygon: public Shape
  {
  public:
    Polygon(const Polygon& other);
    Polygon(Polygon&& other) noexcept;
    Polygon(const point_t* ptr, size_t count);
    ~Polygon() override;

    Polygon& operator=(const Polygon& other);
    Polygon& operator=(Polygon&& other) noexcept;

    double getArea() const override;

    rectangle_t getFrameRect() const override;

    void move(const point_t& new_pos) override;

    void move(double delta_x, double delta_y) override;

    void scale(double factor) override;

    Shape* clone() const override;
  private:
    size_t count_;
    point_t* ptr_;

    point_t getCentroid() const;
  };
}

#endif
