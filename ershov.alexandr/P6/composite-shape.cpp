#include "composite-shape.hpp"
#include <stdexcept>
#include <utility>

namespace ershov
{
  constexpr double half_divisor = 2.0;

  CompositeShape::CompositeShape():
    shapes_(nullptr),
    size_(0),
    capacity_(0)
  {}

  CompositeShape::CompositeShape(const CompositeShape& other):
    shapes_(nullptr),
    size_(0),
    capacity_(0)
  {
    if (other.size_ > 0)
    {
      shapes_ = new Shape*[other.size_];
      capacity_ = other.size_;
      try
      {
        for (size_t i = 0; i < other.size_; ++i)
        {
          shapes_[i] = other.shapes_[i]->clone();
          ++size_;
        }
      }
      catch (...)
      {
        clear();
        delete[] shapes_;
        throw;
      }
    }
  }

  CompositeShape::CompositeShape(CompositeShape&& other) noexcept:
    shapes_(other.shapes_),
    size_(other.size_),
    capacity_(other.capacity_)
  {
    other.shapes_ = nullptr;
    other.size_ = 0;
    other.capacity_ = 0;
  }

  CompositeShape::~CompositeShape()
  {
    clear();
    delete[] shapes_;
  }

  CompositeShape& CompositeShape::operator=(const CompositeShape& other)
  {
    if (this != &other)
    {
      CompositeShape temp(other);
      std::swap(shapes_, temp.shapes_);
      std::swap(size_, temp.size_);
      std::swap(capacity_, temp.capacity_);
    }
    return *this;
  }

  CompositeShape& CompositeShape::operator=(CompositeShape&& other) noexcept
  {
    if (this != &other)
    {
      clear();
      delete[] shapes_;
      shapes_ = other.shapes_;
      size_ = other.size_;
      capacity_ = other.capacity_;
      other.shapes_ = nullptr;
      other.size_ = 0;
      other.capacity_ = 0;
    }
    return *this;
  }

  void CompositeShape::reserve(size_t new_cap)
  {
    if (new_cap <= capacity_)
    {
      return;
    }
    Shape** const new_shapes = new Shape*[new_cap];
    for (size_t i = 0; i < size_; ++i)
    {
      new_shapes[i] = shapes_[i];
    }
    delete[] shapes_;
    shapes_ = new_shapes;
    capacity_ = new_cap;
  }

  void CompositeShape::shrink()
  {
    if (capacity_ == size_)
    {
      return;
    }
    if (size_ == 0)
    {
      delete[] shapes_;
      shapes_ = nullptr;
      capacity_ = 0;
      return;
    }
    Shape** const new_shapes = new Shape*[size_];
    for (size_t i = 0; i < size_; ++i)
    {
      new_shapes[i] = shapes_[i];
    }
    delete[] shapes_;
    shapes_ = new_shapes;
    capacity_ = size_;
  }

  void CompositeShape::add(size_t index, const Shape& shape)
  {
    if (index > size_)
    {
      throw std::out_of_range("Index is out of range");
    }
    Shape* const copy = shape.clone();
    try
    {
      if (size_ == capacity_)
      {
        const size_t new_cap = (capacity_ == 0) ? 1 : capacity_ * 2;
        reserve(new_cap);
      }
      for (size_t i = size_; i > index; --i)
      {
        shapes_[i] = shapes_[i - 1];
      }
      shapes_[index] = copy;
      ++size_;
    }
    catch (...)
    {
      delete copy;
      throw;
    }
  }

  void CompositeShape::append(const Shape& shape)
  {
    add(size_, shape);
  }

  void CompositeShape::preappend(const Shape& shape)
  {
    add(0, shape);
  }

  Shape& CompositeShape::first()
  {
    if (empty())
    {
      throw std::out_of_range("CompositeShape is empty");
    }
    return *shapes_[0];
  }

  const Shape& CompositeShape::first() const
  {
    if (empty())
    {
      throw std::out_of_range("CompositeShape is empty");
    }
    return *shapes_[0];
  }

  Shape& CompositeShape::last()
  {
    if (empty())
    {
      throw std::out_of_range("CompositeShape is empty");
    }
    return *shapes_[size_ - 1];
  }

  const Shape& CompositeShape::last() const
  {
    if (empty())
    {
      throw std::out_of_range("CompositeShape is empty");
    }
    return *shapes_[size_ - 1];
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
    delete shapes_[index];
    for (size_t i = index; i + 1 < size_; ++i)
    {
      shapes_[i] = shapes_[i + 1];
    }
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
      remove(size_ - 1);
    }
  }

  void CompositeShape::clear() noexcept
  {
    for (size_t i = 0; i < size_; ++i)
    {
      delete shapes_[i];
    }
    size_ = 0;
  }

  size_t CompositeShape::size() const noexcept
  {
    return size_;
  }

  size_t CompositeShape::capacity() const noexcept
  {
    return capacity_;
  }

  bool CompositeShape::empty() const noexcept
  {
    return size_ == 0;
  }

  double CompositeShape::getArea() const noexcept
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
    double min_x = first_rect.pos.x - first_rect.width / half_divisor;
    double max_x = first_rect.pos.x + first_rect.width / half_divisor;
    double min_y = first_rect.pos.y - first_rect.height / half_divisor;
    double max_y = first_rect.pos.y + first_rect.height / half_divisor;

    for (size_t i = 1; i < size_; ++i)
    {
      const rectangle_t r = shapes_[i]->getFrameRect();
      const double left = r.pos.x - r.width / half_divisor;
      const double right = r.pos.x + r.width / half_divisor;
      const double bottom = r.pos.y - r.height / half_divisor;
      const double top = r.pos.y + r.height / half_divisor;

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

    const point_t center = {(min_x + max_x) / half_divisor, (min_y + max_y) / half_divisor};
    return {max_x - min_x, max_y - min_y, center};
  }

  void CompositeShape::move(const point_t& target)
  {
    if (empty())
    {
      return;
    }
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
    if (empty())
    {
      return;
    }
    const point_t origin = getFrameRect().pos;
    for (size_t i = 0; i < size_; ++i)
    {
      const point_t frame_before = shapes_[i]->getFrameRect().pos;
      shapes_[i]->move(origin);
      const point_t frame_at_origin = shapes_[i]->getFrameRect().pos;

      const double dx = frame_before.x - frame_at_origin.x;
      const double dy = frame_before.y - frame_at_origin.y;

      shapes_[i]->scale(factor);
      shapes_[i]->move(dx * factor, dy * factor);
    }
  }
}

