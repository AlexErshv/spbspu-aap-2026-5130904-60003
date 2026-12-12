#include "composite-shape.hpp"
#include <stdexcept>
#include <utility>

namespace ershov
{
  constexpr double HALF_DIVISOR = 2.0;

  CompositeShape::CompositeShape():
    shapes_(nullptr),
    size_(0)
  {}

  CompositeShape::CompositeShape(const CompositeShape& other):
    shapes_(nullptr),
    size_(0)
  {
    if (other.size_ == 0)
    {
      return;
    }

    Shape** new_shapes = new Shape*[other.size_];
    size_t created = 0;
    try
    {
      for (; created < other.size_; ++created)
      {
        new_shapes[created] = other.shapes_[created]->clone();
      }
    }
    catch (...)
    {
      for (size_t i = 0; i < created; ++i)
      {
        delete new_shapes[i];
      }
      delete[] new_shapes;
      throw;
    }

    shapes_ = new_shapes;
    size_ = other.size_;
  }

  CompositeShape::CompositeShape(CompositeShape&& other) noexcept:
    shapes_(other.shapes_),
    size_(other.size_)
  {
    other.shapes_ = nullptr;
    other.size_ = 0;
  }

  CompositeShape::~CompositeShape()
  {
    clear();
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

  void CompositeShape::swap(CompositeShape& other) noexcept
  {
    std::swap(shapes_, other.shapes_);
    std::swap(size_, other.size_);
  }

  void CompositeShape::append(const Shape* shape)
  {
    add(shape, size_);
  }

  void CompositeShape::preappend(const Shape* shape)
  {
    add(shape, 0);
  }

  void CompositeShape::add(const Shape* shape, size_t index)
  {
    if (!shape)
    {
      throw std::invalid_argument("Shape pointer cannot be null");
    }
    if (index > size_)
    {
      throw std::out_of_range("Index is out of range");
    }

    Shape* cloned = shape->clone();
    Shape** new_shapes = nullptr;
    try
    {
      new_shapes = new Shape*[size_ + 1];
    }
    catch (...)
    {
      delete cloned;
      throw;
    }

    for (size_t i = 0; i < index; ++i)
    {
      new_shapes[i] = shapes_[i];
    }
    new_shapes[index] = cloned;
    for (size_t i = index; i < size_; ++i)
    {
      new_shapes[i + 1] = shapes_[i];
    }

    delete[] shapes_;
    shapes_ = new_shapes;
    ++size_;
  }

  Shape& CompositeShape::first()
  {
    return at(0);
  }

  const Shape& CompositeShape::first() const
  {
    return at(0);
  }

  Shape& CompositeShape::last()
  {
    if (empty())
    {
      throw std::out_of_range("CompositeShape is empty");
    }
    return at(size_ - 1);
  }

  const Shape& CompositeShape::last() const
  {
    if (empty())
    {
      throw std::out_of_range("CompositeShape is empty");
    }
    return at(size_ - 1);
  }

  Shape& CompositeShape::at(size_t index)
  {
    if (index >= size_)
    {
      throw std::out_of_range("Index is out of range");
    }
    return *shapes_[index];
  }

  const Shape& CompositeShape::at(size_t index) const
  {
    if (index >= size_)
    {
      throw std::out_of_range("Index is out of range");
    }
    return *shapes_[index];
  }

  Shape& CompositeShape::get(size_t index) noexcept
  {
    return *shapes_[index];
  }

  const Shape& CompositeShape::get(size_t index) const noexcept
  {
    return *shapes_[index];
  }

  void CompositeShape::remove(size_t index)
  {
    if (index >= size_)
    {
      throw std::out_of_range("Index is out of range");
    }

    if (size_ == 1)
    {
      clear();
      return;
    }

    Shape** new_shapes = new Shape*[size_ - 1];
    for (size_t i = 0; i < index; ++i)
    {
      new_shapes[i] = shapes_[i];
    }
    for (size_t i = index + 1; i < size_; ++i)
    {
      new_shapes[i - 1] = shapes_[i];
    }

    delete shapes_[index];
    delete[] shapes_;
    shapes_ = new_shapes;
    --size_;
  }

  void CompositeShape::dropFirst()
  {
    remove(0);
  }

  void CompositeShape::dropLast()
  {
    if (empty())
    {
      throw std::out_of_range("CompositeShape is empty");
    }
    remove(size_ - 1);
  }

  void CompositeShape::clear() noexcept
  {
    for (size_t i = 0; i < size_; ++i)
    {
      delete shapes_[i];
    }
    delete[] shapes_;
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
      throw std::logic_error("CompositeShape is empty");
    }

    const rectangle_t first_rect = shapes_[0]->getFrameRect();
    double min_x = first_rect.pos.x - first_rect.width / HALF_DIVISOR;
    double max_x = first_rect.pos.x + first_rect.width / HALF_DIVISOR;
    double min_y = first_rect.pos.y - first_rect.height / HALF_DIVISOR;
    double max_y = first_rect.pos.y + first_rect.height / HALF_DIVISOR;

    for (size_t i = 1; i < size_; ++i)
    {
      const rectangle_t r = shapes_[i]->getFrameRect();
      const double left = r.pos.x - r.width / HALF_DIVISOR;
      const double right = r.pos.x + r.width / HALF_DIVISOR;
      const double bottom = r.pos.y - r.height / HALF_DIVISOR;
      const double top = r.pos.y + r.height / HALF_DIVISOR;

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

    const point_t center = {(min_x + max_x) / HALF_DIVISOR, (min_y + max_y) / HALF_DIVISOR};
    return {max_x - min_x, max_y - min_y, center};
  }

  void CompositeShape::move(const point_t& target)
  {
    const point_t current_center = getFrameRect().pos;
    move(target.x - current_center.x, target.y - current_center.y);
  }

  void CompositeShape::move(double dx, double dy)
  {
    for (size_t i = 0; i < size_; ++i)
    {
      shapes_[i]->move(dx, dy);
    }
  }

  void CompositeShape::scale(double factor)
  {
    if (factor <= 0.0)
    {
      throw std::invalid_argument("Scale factor must be positive");
    }

    const point_t center = getFrameRect().pos;
    for (size_t i = 0; i < size_; ++i)
    {
      const point_t shape_pos = shapes_[i]->getFrameRect().pos;
      shapes_[i]->move(center);
      const point_t at_center = shapes_[i]->getFrameRect().pos;

      const double dx = shape_pos.x - at_center.x;
      const double dy = shape_pos.y - at_center.y;

      shapes_[i]->scale(factor);
      shapes_[i]->move(dx * factor, dy * factor);
    }
  }
}
