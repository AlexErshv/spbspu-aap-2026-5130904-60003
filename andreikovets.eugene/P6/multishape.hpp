#ifndef MULTISHAPE_HPP
#define MULTISHAPE_HPP

#include <cstddef>

#include "../common/shape.hpp"

namespace andreikovets
{
  class MultiShape
  {
  public:
    MultiShape();
    MultiShape(const MultiShape& other);
    MultiShape(MultiShape&& other) noexcept;
    ~MultiShape();
    MultiShape& operator=(const MultiShape& other);
    MultiShape& operator=(MultiShape&& other) noexcept;
    void preappend(Shape* shape);
    void append(Shape* shape);
    void add(Shape* shape, size_t pos);
    Shape& first();
    const Shape& first() const;
    Shape& last();
    const Shape& last() const;
    Shape& at(size_t index);
    const Shape& at(size_t index) const;
    Shape& get(size_t index);
    const Shape& get(size_t index) const;
    void remove(size_t index);
    void dropFirst();
    void dropLast();
    void clear() noexcept;
    size_t size() const noexcept;
    bool empty() const noexcept;

  private:
    Shape** shapes_;
    size_t count_;
  };
}

#endif
