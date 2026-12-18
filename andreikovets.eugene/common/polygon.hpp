#ifndef POLYGON_HPP
#define POLYGON_HPP

#include <cstddef>

#include "shape.hpp"

namespace andreikovets
{
  class Polygon: public Shape
  {
  public:
    Polygon(const Polygon& other);
    Polygon(Polygon&& other) noexcept;
    Polygon(const point_t* vertex, size_t count);
    ~Polygon() override;
    Polygon& operator=(const Polygon& other);
    Polygon& operator=(Polygon&& other) noexcept;
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(double add_x, double add_y) override;
    void move(const point_t& new_pos) override;
    Shape* copy() const override;

  protected:
    void scaleShape(double factor) override;

  private:
    point_t* vertex_;
    size_t count_;
    point_t getPos() const;
  };
}

#endif
