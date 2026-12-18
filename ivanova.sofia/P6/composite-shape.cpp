#include "composite-shape.hpp"
#include <stdexcept>

namespace ivanova
{
  CompositeShape::CompositeShape():
    size_(0),
    shapes_(nullptr)
  {}

  CompositeShape::CompositeShape(const CompositeShape& other):
    size_(other.size_),
    shapes_(nullptr)
  {
    if (size_ == 0)
    {
      return;
    }

    shapes_ = new Shape*[size_]();
    try
    {
      for (std::size_t i = 0; i < size_; ++i)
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

  CompositeShape& CompositeShape::operator=(const CompositeShape& other)
  {
    if (this != &other)
    {
      Shape** new_shapes = nullptr;
      if (other.size_ > 0)
      {
        new_shapes = new Shape*[other.size_]();
        try
        {
          for (std::size_t i = 0; i < other.size_; ++i)
          {
            new_shapes[i] = other.shapes_[i]->clone();
          }
        }
        catch (...)
        {
          for (std::size_t i = 0; i < other.size_; ++i)
          {
            delete new_shapes[i];
          }
          delete[] new_shapes;
          throw;
        }
      }

      clear();
      shapes_ = new_shapes;
      size_ = other.size_;
    }
    return *this;
  }

  CompositeShape& CompositeShape::operator=(CompositeShape&& other) noexcept
  {
    if (this != &other)
    {
      clear();
      size_ = other.size_;
      shapes_ = other.shapes_;
      other.size_ = 0;
      other.shapes_ = nullptr;
    }
    return *this;
  }

  void CompositeShape::preappend(const Shape& shape)
  {
    add(shape, 0);
  }

  void CompositeShape::append(const Shape& shape)
  {
    add(shape, size_);
  }

  void CompositeShape::add(const Shape& shape, std::size_t index)
  {
    if (index > size_)
    {
      throw std::out_of_range("Index out of range");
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

    for (std::size_t i = 0; i < index; ++i)
    {
      new_shapes[i] = shapes_[i];
    }
    for (std::size_t i = index; i < size_; ++i)
    {
      new_shapes[i + 1] = shapes_[i];
    }

    delete[] shapes_;
    shapes_ = new_shapes;
    ++size_;
  }

  Shape& CompositeShape::first()
  {
    if (empty())
    {
      throw std::out_of_range("CompositeShape is empty");
    }
    return *(shapes_[0]);
  }

  const Shape& CompositeShape::first() const
  {
    if (empty())
    {
      throw std::out_of_range("CompositeShape is empty");
    }
    return *(shapes_[0]);
  }

  Shape& CompositeShape::last()
  {
    if (empty())
    {
      throw std::out_of_range("CompositeShape is empty");
    }
    return *(shapes_[size_ - 1]);
  }

  const Shape& CompositeShape::last() const
  {
    if (empty())
    {
      throw std::out_of_range("CompositeShape is empty");
    }
    return *(shapes_[size_ - 1]);
  }

  Shape& CompositeShape::at(std::size_t index)
  {
    if (index >= size_)
    {
      throw std::out_of_range("Index out of range");
    }
    return *(shapes_[index]);
  }

  const Shape& CompositeShape::at(std::size_t index) const
  {
    if (index >= size_)
    {
      throw std::out_of_range("Index out of range");
    }
    return *(shapes_[index]);
  }

  Shape& CompositeShape::get(std::size_t index) noexcept
  {
    return *(shapes_[index]);
  }

  const Shape& CompositeShape::get(std::size_t index) const noexcept
  {
    return *(shapes_[index]);
  }

  void CompositeShape::remove(std::size_t index)
  {
    if (index >= size_)
    {
      throw std::out_of_range("Index out of range");
    }

    if (size_ == 1)
    {
      clear();
      return;
    }

    Shape** const new_shapes = new Shape*[size_ - 1]();
    for (std::size_t i = 0; i < index; ++i)
    {
      new_shapes[i] = shapes_[i];
    }
    for (std::size_t i = index + 1; i < size_; ++i)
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
      throw std::out_of_range("CompositeShape is empty");
    }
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
    for (std::size_t i = 0; i < size_; ++i)
    {
      delete shapes_[i];
    }
    delete[] shapes_;
    shapes_ = nullptr;
    size_ = 0;
  }

  std::size_t CompositeShape::size() const noexcept
  {
    return size_;
  }

  bool CompositeShape::empty() const noexcept
  {
    return size_ == 0;
  }
}
