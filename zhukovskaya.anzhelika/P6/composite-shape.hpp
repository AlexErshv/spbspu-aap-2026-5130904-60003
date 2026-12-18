#ifndef COMPOSITE_SHAPE_HPP
#define COMPOSITE_SHAPE_HPP
#include "../common/shape.hpp"
#include <cstddef>
namespace zhukovskaya
{
  class CompositeShape
  {
  private:
    Shape** shapes_;
    size_t cnt_;

  public:
    CompositeShape();
    ~CompositeShape();
    CompositeShape(const CompositeShape& other);
    CompositeShape(CompositeShape&& other) noexcept;
    CompositeShape& operator=(const CompositeShape& other);
    CompositeShape& operator=(CompositeShape&& other) noexcept;

    void append(Shape* shape);
    void preappend(Shape* shape);
    void add(size_t ind, Shape* shape);

    void remove(size_t ind);
    void dropFirst();
    void dropLast();
    void clear() noexcept;

    Shape& last();
    const Shape& last() const;
    Shape& first();
    const Shape& first() const;
    Shape& get(size_t ind);
    const Shape& get(size_t ind) const;
    Shape& at(size_t ind) noexcept;
    const Shape& at(size_t ind) const noexcept;

    size_t size() const noexcept;
    bool empty() const noexcept;
  };
}
#endif
