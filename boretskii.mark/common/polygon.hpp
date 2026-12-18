#ifndef POLYGON_HPP
#define POLYGON_HPP
#include <cstddef>
#include "shape.hpp"

namespace boretskii
{
  class Polygon: public Shape
  {
  public:
    Polygon(const point_t* vertices, size_t vertices_count);
    Polygon(const Polygon& other);
    Polygon(Polygon&& other) noexcept;
    ~Polygon() override;

    Polygon& operator=(const Polygon& other);
    Polygon& operator=(Polygon&& other) noexcept;

    double getArea() const override;
    Shape* clone() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t& point) override;
    void move(double dx, double dy) override;
    void scale(double k) override;

  private:
    point_t* vertices_;
    size_t vertices_count_;
    point_t center_;
  };
}

#endif
