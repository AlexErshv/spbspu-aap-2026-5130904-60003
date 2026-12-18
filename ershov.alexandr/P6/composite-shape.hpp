#ifndef COMPOSITE_SHAPE_HPP
#define COMPOSITE_SHAPE_HPP

#include <cstddef>
#include "../common/shape.hpp"

namespace ershov
{
  class CompositeShape
  {
  public:
    CompositeShape();
    CompositeShape(const CompositeShape& other);
    CompositeShape(CompositeShape&& other) noexcept;
    ~CompositeShape();

    CompositeShape& operator=(const CompositeShape& other);
    CompositeShape& operator=(CompositeShape&& other) noexcept;

    void append(const Shape& shape);
    void preappend(const Shape& shape);
    void add(size_t index, const Shape& shape);

    Shape& first();
    const Shape& first() const;
    Shape& last();
    const Shape& last() const;

    Shape& at(size_t index);
    const Shape& at(size_t index) const;
    Shape& get(size_t index) noexcept;
    const Shape& get(size_t index) const noexcept;

    void remove(size_t index);
    void dropFirst();
    void dropLast();
    void clear() noexcept;

    size_t size() const noexcept;
    size_t capacity() const noexcept;
    bool empty() const noexcept;

    void reserve(size_t new_cap);
    void shrink();

    double getArea() const noexcept;
    rectangle_t getFrameRect() const;
    void move(const point_t& target);
    void move(double dx, double dy);
    void scale(double factor);

  private:
    Shape** shapes_;
    size_t size_;
    size_t capacity_;
  };
}

#endif

