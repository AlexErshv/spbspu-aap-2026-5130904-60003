
#include "composite-shape.hpp"
#include <stdexcept>

namespace babushkina
{
  CompositeShape::CompositeShape():
    shapes_(nullptr),
    size_(0)
  {}

  CompositeShape::CompositeShape(const CompositeShape& other):
    shapes_(nullptr),
    size_(other.size_)
  {
    if (other.size_ != 0)
    {
      shapes_ = new Shape*[other.size_]();
    }

    try
    {
      for (size_t i = 0; i < other.size_; i++)
      {
        shapes_[i] = other.shapes_[i]->clone();
      }
    }
    catch (...)
    {
      clear();
      throw;
    }
  }

  CompositeShape& CompositeShape::operator=(const CompositeShape& other)
  {
    if (this == &other)
    {
      return *this;
    }
    CompositeShape new_shapes(other);

    clear();

    shapes_ = new_shapes.shapes_;
    size_ = new_shapes.size_;

    new_shapes.shapes_ = nullptr;
    new_shapes.size_ = 0;

    return *this;
  }
  CompositeShape::CompositeShape(CompositeShape&& other) noexcept:
    shapes_(other.shapes_),
    size_(other.size_)
  {
    other.shapes_ = nullptr;
    other.size_ = 0;
  }

  CompositeShape& CompositeShape::operator=(CompositeShape&& other) noexcept
  {
    if (this == &other)
    {
      return *this;
    }

    clear();

    shapes_ = other.shapes_;
    size_ = other.size_;

    other.shapes_ = nullptr;
    other.size_ = 0;

    return *this;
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

  CompositeShape::~CompositeShape()
  {
    clear();
  }

  void CompositeShape::add(const Shape& shape, size_t index)
  {
    if (index > size_)
    {
      throw std::out_of_range("Error: index is out of range");
    }

    Shape** const new_shapes = new Shape*[size_ + 1]();

    try
    {
      new_shapes[index] = shape.clone();
    }
    catch (...)
    {
      delete[] new_shapes;
      throw;
    }

    for (size_t i = 0; i < index; ++i)
    {
      new_shapes[i] = shapes_[i];
    }

    for (size_t i = index; i < size_; ++i)
    {
      new_shapes[i + 1] = shapes_[i];
    }

    delete[] shapes_;

    shapes_ = new_shapes;
    ++size_;
  }

  void CompositeShape::append(const Shape& shape)
  {
    add(shape, size_);
  }

  void CompositeShape::preappend(const Shape& shape)
  {
    add(shape, 0);
  }

  Shape& CompositeShape::first()
  {
    if (empty())
    {
      throw std::out_of_range("Error: composite shape is empty");
    }

    return *shapes_[0];
  }

  const Shape& CompositeShape::first() const
  {
    if (empty())
    {
      throw std::out_of_range("Error: composite shape is empty");
    }

    return *shapes_[0];
  }

  Shape& CompositeShape::last()
  {
    if (empty())
    {
      throw std::out_of_range("Error: composite shape is empty");
    }

    return *shapes_[size_ - 1];
  }

  const Shape& CompositeShape::last() const
  {
    if (empty())
    {
      throw std::out_of_range("Error: composite shape is empty");
    }

    return *shapes_[size_ - 1];
  }

  Shape& CompositeShape::at(size_t index)
  {
    if (index >= size_)
    {
      throw std::out_of_range("Error: index is out of range");
    }

    return *shapes_[index];
  }

  const Shape& CompositeShape::at(size_t index) const
  {
    if (index >= size_)
    {
      throw std::out_of_range("Error: index is out of range");
    }

    return *shapes_[index];
  }

  Shape& CompositeShape::get(size_t index)
  {
    return at(index);
  }

  const Shape& CompositeShape::get(size_t index) const
  {
    return at(index);
  }

  void CompositeShape::remove(size_t index)
  {
    if (index >= size_)
    {
      throw std::out_of_range("Error: index is out of range");
    }

    if (size_ == 1)
    {
      clear();
      return;
    }

    Shape** const new_shapes = new Shape*[size_ - 1]();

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
    if (empty())
    {
      throw std::out_of_range("Error: composite shape is empty");
    }

    remove(0);
  }

  void CompositeShape::dropLast()
  {
    if (empty())
    {
      throw std::out_of_range("Error: composite shape is empty");
    }

    remove(size_ - 1);
  }

  size_t CompositeShape::size() const
  {
    return size_;
  }

  bool CompositeShape::empty() const
  {
    return size_ == 0;
  }
}
