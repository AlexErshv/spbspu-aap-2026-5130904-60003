#include "composite-shape.hpp"
#include <limits>
#include <stdexcept>
#include <utility>

namespace kudrenok
{
  namespace
  {
    const double half = 0.5;
    const size_t one = 1;

    void freeShapes(Shape** shapes) noexcept
    {
      delete[] shapes;
    }
  }

  CompositeShape::CompositeShape():
    size_(0),
    shapes_(nullptr)
  {}

  CompositeShape::CompositeShape(const CompositeShape& other):
    size_(other.size_),
    shapes_(other.size_ > 0 ? new Shape*[other.size_]{nullptr} : nullptr)
  {
    for (size_t i = 0; i < size_; ++i)
    {
      shapes_[i] = other.shapes_[i];
    }
  }

  CompositeShape::CompositeShape(CompositeShape&& other) noexcept:
    size_(other.size_),
    shapes_(other.shapes_)
  {
    other.size_ = 0;
    other.shapes_ = nullptr;
  }

  CompositeShape::~CompositeShape()
  {
    clear();
  }

  void CompositeShape::swap(CompositeShape& other) noexcept
  {
    std::swap(size_, other.size_);
    std::swap(shapes_, other.shapes_);
  }

  CompositeShape& CompositeShape::operator=(const CompositeShape& other)
  {
    if (this != &other)
    {
      CompositeShape temp(other);
      swap(temp);
    }
    return *this;
  }

  CompositeShape& CompositeShape::operator=(CompositeShape&& other) noexcept
  {
    if (this != &other)
    {
      clear();
      swap(other);
    }
    return *this;
  }

  void CompositeShape::add(size_t index, Shape* shape)
  {
    if (!shape)
    {
      throw std::invalid_argument("Null shape pointer");
    }
    if (index > size_)
    {
      throw std::out_of_range("Index out of range");
    }
    if (size_ == std::numeric_limits< size_t >::max())
    {
      throw std::overflow_error("CompositeShape size overflow");
    }

    Shape** const new_shapes = new Shape*[size_ + one];

    for (size_t i = 0; i < index; ++i)
    {
      new_shapes[i] = shapes_[i];
    }
    new_shapes[index] = shape;
    for (size_t i = index; i < size_; ++i)
    {
      new_shapes[i + one] = shapes_[i];
    }

    delete[] shapes_;
    shapes_ = new_shapes;
    ++size_;
  }

  void CompositeShape::append(Shape* shape)
  {
    add(size_, shape);
  }

  void CompositeShape::preappend(Shape* shape)
  {
    add(0, shape);
  }

  Shape& CompositeShape::first()
  {
    if (empty())
    {
      throw std::out_of_range("CompositeShape is empty");
    }
    return get(0);
  }

  const Shape& CompositeShape::first() const
  {
    if (empty())
    {
      throw std::out_of_range("CompositeShape is empty");
    }
    return get(0);
  }

  Shape& CompositeShape::last()
  {
    if (empty())
    {
      throw std::out_of_range("CompositeShape is empty");
    }
    return get(size_ - one);
  }

  const Shape& CompositeShape::last() const
  {
    if (empty())
    {
      throw std::out_of_range("CompositeShape is empty");
    }
    return get(size_ - one);
  }

  Shape& CompositeShape::get(size_t index)
  {
    return *(shapes_[index]);
  }

  const Shape& CompositeShape::get(size_t index) const
  {
    return *(shapes_[index]);
  }

  Shape& CompositeShape::at(size_t index)
  {
    if (index >= size_)
    {
      throw std::out_of_range("Index out of range");
    }
    return *(shapes_[index]);
  }

  const Shape& CompositeShape::at(size_t index) const
  {
    if (index >= size_)
    {
      throw std::out_of_range("Index out of range");
    }
    return *(shapes_[index]);
  }

  void CompositeShape::remove(size_t index)
  {
    if (index >= size_)
    {
      throw std::out_of_range("Index out of range");
    }

    if (size_ == one)
    {
      clear();
      return;
    }

    Shape** const new_shapes = new Shape*[size_ - one];
    for (size_t i = 0; i < index; ++i)
    {
      new_shapes[i] = shapes_[i];
    }
    for (size_t i = index + one; i < size_; ++i)
    {
      new_shapes[i - one] = shapes_[i];
    }

    delete[] shapes_;
    shapes_ = new_shapes;
    --size_;
  }

  void CompositeShape::dropFirst()
  {
    if (!empty())
    {
      remove(0);
    }
  }

  void CompositeShape::dropLast()
  {
    if (!empty())
    {
      remove(size_ - one);
    }
  }

  void CompositeShape::clear() noexcept
  {
    freeShapes(shapes_);
    shapes_ = nullptr;
    size_ = 0;
  }

  size_t CompositeShape::size() const noexcept
  {
    return size_;
  }

  bool CompositeShape::empty() const noexcept
  {
    return size_ == 0;
  }

  double CompositeShape::getArea() const
  {
    double total = 0.0;
    for (size_t i = 0; i < size_; ++i)
    {
      total += shapes_[i]->getArea();
    }
    return total;
  }

  rectangle_t CompositeShape::getFrameRect() const
  {
    if (empty())
    {
      return {0.0, 0.0, {0.0, 0.0}};
    }

    const rectangle_t first_box = shapes_[0]->getFrameRect();
    double min_x = first_box.pos.x - first_box.width * half;
    double max_x = first_box.pos.x + first_box.width * half;
    double min_y = first_box.pos.y - first_box.height * half;
    double max_y = first_box.pos.y + first_box.height * half;

    for (size_t i = one; i < size_; ++i)
    {
      const rectangle_t box = shapes_[i]->getFrameRect();
      const double left = box.pos.x - box.width * half;
      const double right = box.pos.x + box.width * half;
      const double bottom = box.pos.y - box.height * half;
      const double top = box.pos.y + box.height * half;

      if (left < min_x)
      {
        min_x = left;
      }
      if (right > max_x)
      {
        max_x = right;
      }
      if (bottom < min_y)
      {
        min_y = bottom;
      }
      if (top > max_y)
      {
        max_y = top;
      }
    }

    const double w = max_x - min_x;
    const double h = max_y - min_y;
    return {w, h, {min_x + w * half, min_y + h * half}};
  }

  void CompositeShape::move(const point_t& pos) noexcept
  {
    const point_t center = getFrameRect().pos;
    move(pos.x - center.x, pos.y - center.y);
  }

  void CompositeShape::move(double dx, double dy) noexcept
  {
    for (size_t i = 0; i < size_; ++i)
    {
      shapes_[i]->move(dx, dy);
    }
  }

  void CompositeShape::scale(double k)
  {
    if (k <= 0.0)
    {
      throw std::invalid_argument("Invalid scale");
    }

    const point_t center = getFrameRect().pos;
    for (size_t i = 0; i < size_; ++i)
    {
      const rectangle_t r1 = shapes_[i]->getFrameRect();
      shapes_[i]->move(center);
      const rectangle_t r2 = shapes_[i]->getFrameRect();

      const double dx = (r1.pos.x - r2.pos.x) * k;
      const double dy = (r1.pos.y - r2.pos.y) * k;

      shapes_[i]->scale(k);
      shapes_[i]->move(dx, dy);
    }
  }
}
