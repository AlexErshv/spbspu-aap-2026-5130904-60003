#ifndef COMPLEXFIG_HPP
#define COMPLEXFIG_HPP

#include "../common/shape.hpp"
#include <cstddef>

namespace somov
{
  class Figure
  {
  public:
    Figure();
    Figure(const Figure&);
    Figure& operator=(const Figure&);
    Figure(Figure&&) noexcept;
    Figure& operator=(Figure&&) noexcept;
    ~Figure();

    void preappend(const Shape&);
    void append(const Shape&);
    void add(const Shape&, size_t);
    Shape& last();
    const Shape& last() const;
    Shape& first();
    const Shape& first() const;
    Shape& at(size_t);
    const Shape& at(size_t) const;
    Shape& get(size_t) noexcept;
    const Shape& get(size_t) const;
    void remove(size_t);
    void dropFirst();
    void dropLast();
    void clear() noexcept;
    size_t size() const noexcept;
    bool empty() const noexcept;
  private:
    void checkPosition(size_t) const;
    Shape** shapes_;
    size_t k_;
  };

  void scaleShapes(Figure&, const point_t&, double);
  void printInformation(const Figure&);
}

#endif
