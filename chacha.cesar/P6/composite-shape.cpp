#include "composite-shape.hpp"

#include <stdexcept>

namespace chacha
{
  const double half = 0.5;
  const size_t initial_capacity = 2;

  CompositeShape::CompositeShape():
    shapes_(nullptr),
    size_(0),
    capacity_(0)
  {}

  CompositeShape::CompositeShape(const CompositeShape& other):
    shapes_(nullptr),
    size_(0),
    capacity_(other.capacity_)
  {
    shapes_ = capacity_ > 0 ? new Shape*[capacity_] : nullptr;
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

  CompositeShape::CompositeShape(CompositeShape&& other) noexcept:
    shapes_(other.shapes_),
    size_(other.size_),
    capacity_(other.capacity_)
  {
    other.shapes_ = nullptr;
    other.size_ = 0;
    other.capacity_ = 0;
  }

  CompositeShape& CompositeShape::operator=(const CompositeShape& other)
  {
    if (this != &other)
    {
      CompositeShape temp(other);
      Shape** const tmp_shapes = shapes_;
      shapes_ = temp.shapes_;
      temp.shapes_ = tmp_shapes;

      const size_t tmp_size = size_;
      size_ = temp.size_;
      temp.size_ = tmp_size;

      const size_t tmp_cap = capacity_;
      capacity_ = temp.capacity_;
      temp.capacity_ = tmp_cap;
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

  CompositeShape::~CompositeShape()
  {
    clear();
    delete[] shapes_;
  }

  void CompositeShape::resize(size_t new_capacity)
  {
    if (new_capacity == 0)
    {
      clear();
      delete[] shapes_;
      shapes_ = nullptr;
      capacity_ = 0;
      return;
    }
    Shape** const new_shapes = new Shape*[new_capacity];
    for (size_t i = 0; i < size_; ++i)
    {
      new_shapes[i] = shapes_[i];
    }
    delete[] shapes_;
    shapes_ = new_shapes;
    capacity_ = new_capacity;
  }

  void CompositeShape::preappend(Shape* shape)
  {
    add(shape, 0);
  }

  void CompositeShape::append(Shape* shape)
  {
    add(shape, size_);
  }

  void CompositeShape::add(Shape* shape, size_t index)
  {
    if (!shape)
    {
      return;
    }
    Shape* copy = nullptr;
    try
    {
      if (index > size_)
      {
        throw std::out_of_range("Index out of range");
      }
      if (size_ == capacity_)
      {
        resize(capacity_ == 0 ? initial_capacity : capacity_ * initial_capacity);
      }
      copy = shape->clone();
    }
    catch (...)
    {
      delete shape;
      throw;
    }
    delete shape;

    for (size_t i = size_; i > index; --i)
    {
      shapes_[i] = shapes_[i - 1];
    }
    shapes_[index] = copy;
    ++size_;
  }

  Shape* CompositeShape::first() const
  {
    if (empty())
    {
      throw std::out_of_range("Composite is empty");
    }
    return shapes_[0];
  }

  Shape* CompositeShape::last() const
  {
    if (empty())
    {
      throw std::out_of_range("Composite is empty");
    }
    return shapes_[size_ - 1];
  }

  Shape* CompositeShape::at(size_t index) const
  {
    if (index >= size_)
    {
      throw std::out_of_range("Index out of range");
    }
    return shapes_[index];
  }

  Shape* CompositeShape::get(size_t index) const
  {
    if (index >= size_)
    {
      return nullptr;
    }
    return shapes_[index];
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

  void CompositeShape::clear()
  {
    for (size_t i = 0; i < size_; ++i)
    {
      delete shapes_[i];
    }
    size_ = 0;
  }

  size_t CompositeShape::size() const
  {
    return size_;
  }

  bool CompositeShape::empty() const
  {
    return size_ == 0;
  }

  void CompositeShape::reserve(size_t new_capacity)
  {
    if (new_capacity > capacity_)
    {
      resize(new_capacity);
    }
  }

  void CompositeShape::shrink()
  {
    if (size_ < capacity_)
    {
      resize(size_);
    }
  }

  size_t CompositeShape::capacity() const
  {
    return capacity_;
  }

  Shape* CompositeShape::clone() const
  {
    return new CompositeShape(*this);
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

    const rectangle_t first_rect = shapes_[0]->getFrameRect();
    double min_x = first_rect.pos.x - first_rect.width * half;
    double max_x = first_rect.pos.x + first_rect.width * half;
    double min_y = first_rect.pos.y - first_rect.height * half;
    double max_y = first_rect.pos.y + first_rect.height * half;

    for (size_t i = 1; i < size_; ++i)
    {
      const rectangle_t curr = shapes_[i]->getFrameRect();

      if (curr.pos.x - curr.width * half < min_x)
      {
        min_x = curr.pos.x - curr.width * half;
      }
      if (curr.pos.x + curr.width * half > max_x)
      {
        max_x = curr.pos.x + curr.width * half;
      }
      if (curr.pos.y - curr.height * half < min_y)
      {
        min_y = curr.pos.y - curr.height * half;
      }
      if (curr.pos.y + curr.height * half > max_y)
      {
        max_y = curr.pos.y + curr.height * half;
      }
    }
    return {max_x - min_x, max_y - min_y, {(min_x + max_x) * half, (min_y + max_y) * half}};
  }

  void CompositeShape::move(double dx, double dy)
  {
    for (size_t i = 0; i < size_; ++i)
    {
      shapes_[i]->move(dx, dy);
    }
  }

  void CompositeShape::move(const point_t& new_pos)
  {
    const rectangle_t frame = getFrameRect();
    move(new_pos.x - frame.pos.x, new_pos.y - frame.pos.y);
  }

  void CompositeShape::scale(double factor)
  {
    if (factor <= 0)
    {
      throw std::invalid_argument("Factor must be positive");
    }

    const rectangle_t frame = getFrameRect();
    for (size_t i = 0; i < size_; ++i)
    {
      const point_t shape_center = shapes_[i]->getFrameRect().pos;
      const double dx = shape_center.x - frame.pos.x;
      const double dy = shape_center.y - frame.pos.y;
      shapes_[i]->move(-dx, -dy);
      shapes_[i]->scale(factor);
      shapes_[i]->move(dx * factor, dy * factor);
    }
  }
}
