#include "composite-shape.hpp"
#include <stdexcept>
#include <utility>

namespace boretskii
{
  constexpr double half = 2.0;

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
    if (other.size_ == 0)
    {
      return;
    }

    try
    {
      shapes_ = new Shape*[other.capacity_];
      capacity_ = other.capacity_;
      for (size_t i = 0; i < other.size_; ++i)
      {
        shapes_[i] = other.shapes_[i]->clone();
        ++size_;
      }
    }
    catch (...)
    {
      clear();
      throw;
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
  }

  CompositeShape& CompositeShape::operator=(const CompositeShape& other)
  {
    if (this != &other)
    {
      CompositeShape copy(other);
      swap(copy);
    }
    return *this;
  }

  CompositeShape& CompositeShape::operator=(CompositeShape&& other) noexcept
  {
    if (this != &other)
    {
      CompositeShape moved(std::move(other));
      swap(moved);
    }
    return *this;
  }

  void CompositeShape::swap(CompositeShape& other) noexcept
  {
    std::swap(shapes_, other.shapes_);
    std::swap(size_, other.size_);
    std::swap(capacity_, other.capacity_);
  }

  double CompositeShape::getArea() const
  {
    double total_area = 0.0;
    for (size_t i = 0; i < size_; ++i)
    {
      total_area += shapes_[i]->getArea();
    }
    return total_area;
  }

  Shape* CompositeShape::clone() const
  {
    return new CompositeShape(*this);
  }

  rectangle_t CompositeShape::getFrameRect() const
  {
    if (size_ == 0)
    {
      return {0.0, 0.0, {0.0, 0.0}};
    }

    const rectangle_t first_frame = shapes_[0]->getFrameRect();
    double min_x = first_frame.pos.x - first_frame.width / half;
    double max_x = first_frame.pos.x + first_frame.width / half;
    double min_y = first_frame.pos.y - first_frame.height / half;
    double max_y = first_frame.pos.y + first_frame.height / half;

    for (size_t i = 1; i < size_; ++i)
    {
      const rectangle_t frame = shapes_[i]->getFrameRect();

      const double left = frame.pos.x - frame.width / half;
      const double right = frame.pos.x + frame.width / half;
      const double bottom = frame.pos.y - frame.height / half;
      const double top = frame.pos.y + frame.height / half;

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

    return {max_x - min_x, max_y - min_y, {(max_x + min_x) / half, (max_y + min_y) / half}};
  }

  void CompositeShape::move(const point_t& point)
  {
    if (size_ > 0)
    {
      const rectangle_t frame = getFrameRect();
      const double dx = point.x - frame.pos.x;
      const double dy = point.y - frame.pos.y;
      move(dx, dy);
    }
  }

  void CompositeShape::move(double dx, double dy)
  {
    for (size_t i = 0; i < size_; ++i)
    {
      shapes_[i]->move(dx, dy);
    }
  }

  void CompositeShape::scale(double k)
  {
    if (k <= 0)
    {
      throw std::invalid_argument("Scale factor must be positive");
    }

    if (size_ == 0)
    {
      return;
    }

    const rectangle_t frame = getFrameRect();
    const point_t center = frame.pos;

    for (size_t i = 0; i < size_; ++i)
    {
      const point_t old_pos = shapes_[i]->getFrameRect().pos;

      shapes_[i]->scale(k);

      const double dx = (k - 1.0) * (old_pos.x - center.x);
      const double dy = (k - 1.0) * (old_pos.y - center.y);

      shapes_[i]->move(dx, dy);
    }
  }

  void CompositeShape::append(Shape* shape)
  {
    add(shape, size_);
  }

  void CompositeShape::preappend(Shape* shape)
  {
    add(shape, 0);
  }

  void CompositeShape::add(Shape* shape, size_t index)
  {
    if (index > size_)
    {
      throw std::out_of_range("Index out of range");
    }

    if (size_ == capacity_)
    {
      reserve(capacity_ == 0 ? 1 : capacity_ * 2);
    }

    for (size_t i = size_; i > index; --i)
    {
      shapes_[i] = shapes_[i - 1];
    }
    shapes_[index] = shape;
    ++size_;
  }

  Shape& CompositeShape::first()
  {
    if (size_ == 0)
    {
      throw std::out_of_range("Composite shape is empty");
    }
    return *shapes_[0];
  }

  const Shape& CompositeShape::first() const
  {
    if (size_ == 0)
    {
      throw std::out_of_range("Composite shape is empty");
    }
    return *shapes_[0];
  }

  Shape& CompositeShape::last()
  {
    if (size_ == 0)
    {
      throw std::out_of_range("Composite shape is empty");
    }
    return *shapes_[size_ - 1];
  }

  const Shape& CompositeShape::last() const
  {
    if (size_ == 0)
    {
      throw std::out_of_range("Composite shape is empty");
    }
    return *shapes_[size_ - 1];
  }

  Shape& CompositeShape::get(size_t index) noexcept
  {
    return *shapes_[index];
  }

  const Shape& CompositeShape::get(size_t index) const noexcept
  {
    return *shapes_[index];
  }

  Shape& CompositeShape::at(size_t index)
  {
    if (index >= size_)
    {
      throw std::out_of_range("Index out of range");
    }
    return *shapes_[index];
  }

  const Shape& CompositeShape::at(size_t index) const
  {
    if (index >= size_)
    {
      throw std::out_of_range("Index out of range");
    }
    return *shapes_[index];
  }

  void CompositeShape::remove(size_t index)
  {
    if (index >= size_)
    {
      throw std::out_of_range("Index out of range");
    }

    delete shapes_[index];

    for (size_t i = index; i < size_ - 1; ++i)
    {
      shapes_[i] = shapes_[i + 1];
    }
    --size_;
  }

  void CompositeShape::dropFirst()
  {
    remove(0);
  }

  void CompositeShape::dropLast()
  {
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
    capacity_ = 0;
  }

  size_t CompositeShape::size() const noexcept
  {
    return size_;
  }

  bool CompositeShape::empty() const noexcept
  {
    return size_ == 0;
  }

  void CompositeShape::reserve(size_t new_capacity)
  {
    if (new_capacity > capacity_)
    {
      Shape** const new_shapes = new Shape*[new_capacity];
      for (size_t i = 0; i < size_; ++i)
      {
        new_shapes[i] = shapes_[i];
      }
      delete[] shapes_;
      shapes_ = new_shapes;
      capacity_ = new_capacity;
    }
  }

  void CompositeShape::shrink()
  {
    if (size_ < capacity_)
    {
      if (size_ == 0)
      {
        delete[] shapes_;
        shapes_ = nullptr;
        capacity_ = 0;
      }
      else
      {
        Shape** const new_shapes = new Shape*[size_];
        for (size_t i = 0; i < size_; ++i)
        {
          new_shapes[i] = shapes_[i];
        }
        delete[] shapes_;
        shapes_ = new_shapes;
        capacity_ = size_;
      }
    }
  }

  size_t CompositeShape::capacity() const noexcept
  {
    return capacity_;
  }
}
