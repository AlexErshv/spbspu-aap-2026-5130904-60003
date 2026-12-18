#ifndef COMPOSITE_SHAPE_HPP
#define COMPOSITE_SHAPE_HPP

#include <cstddef>
#include "../common/shape.hpp"

namespace khaustov
{
  class CompositeShape
  {
  public:
    CompositeShape();
    ~CompositeShape();

    CompositeShape(const CompositeShape& other);
    CompositeShape(CompositeShape&& other) noexcept;

    CompositeShape& operator=(const CompositeShape& other);
    CompositeShape& operator=(CompositeShape&& other) noexcept;

    void append(const Shape& figure);
    void preappend(const Shape& figure);
    void add(const Shape& figure, size_t position);

    Shape& first();
    const Shape& first() const;

    Shape& last();
    const Shape& last() const;

    Shape& at(size_t position);
    const Shape& at(size_t position) const;

    Shape& get(size_t position);
    const Shape& get(size_t position) const;

    void remove(size_t position);
    void dropFirst();
    void dropLast();
    void clear() noexcept;

    size_t size() const;
    bool empty() const;

  private:
    Shape** figures_;
    size_t size_;

    void checkPosition(size_t position) const;
  };
}

#endif
