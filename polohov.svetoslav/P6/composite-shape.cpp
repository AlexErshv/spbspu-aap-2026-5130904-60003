#include "composite-shape.hpp"
#include <stdexcept>
#include <utility>

polohov::CompositeShape::CompositeShape() noexcept:
  shapes_(nullptr),
  size_(0),
  capacity_(0)
{}

polohov::CompositeShape::CompositeShape(const CompositeShape &other):
  shapes_(nullptr),
  size_(other.size_),
  capacity_(other.size_)
{
  if (size_ != 0)
  {
    shapes_ = new Shape *[size_]
    {
    };
  }

  try
  {
    for (std::size_t i = 0; i < size_; ++i)
    {
      shapes_[i] = other.shapes_[i]->clone();
    }
  }
  catch (...)
  {
    for (std::size_t i = 0; i < size_; ++i)
    {
      delete shapes_[i];
    }
    delete[] shapes_;
    shapes_ = nullptr;
    size_ = 0;
    capacity_ = 0;
    throw;
  }
}

polohov::CompositeShape::CompositeShape(CompositeShape &&other) noexcept:
  shapes_(other.shapes_),
  size_(other.size_),
  capacity_(other.capacity_)
{
  other.shapes_ = nullptr;
  other.size_ = 0;
  other.capacity_ = 0;
}

polohov::CompositeShape::~CompositeShape()
{
  clear();
}

polohov::CompositeShape &polohov::CompositeShape::operator=(const CompositeShape &other)
{
  if (this != &other)
  {
    Shape **new_shapes = nullptr;

    if (other.size_ > 0)
    {
      new_shapes = new Shape *[other.size_]
      {
      };
    }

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

    clear();

    shapes_ = new_shapes;
    size_ = other.size_;
    capacity_ = other.size_;
  }

  return *this;
}

polohov::CompositeShape &polohov::CompositeShape::operator=(CompositeShape &&other) noexcept
{
  if (this != &other)
  {
    clear();
    shapes_ = other.shapes_;
    size_ = other.size_;
    other.shapes_ = nullptr;
    other.size_ = 0;
    capacity_ = other.capacity_;
    other.capacity_ = 0;
  }
  return *this;
}

void polohov::CompositeShape::preappend(const Shape &shape)
{
  insert(shape, 0);
}

void polohov::CompositeShape::append(const Shape &shape)
{
  insert(shape, size_);
}

void polohov::CompositeShape::add(const Shape &shape, std::size_t index)
{
  insert(shape, index);
}

polohov::Shape &polohov::CompositeShape::first()
{
  return at(0);
}

const polohov::Shape &polohov::CompositeShape::first() const
{
  return at(0);
}

polohov::Shape &polohov::CompositeShape::last()
{
  if (empty())
  {
    throw std::out_of_range("CompositeShape is empty");
  }
  return at(size_ - 1);
}

const polohov::Shape &polohov::CompositeShape::last() const
{
  if (empty())
  {
    throw std::out_of_range("CompositeShape is empty");
  }
  return at(size_ - 1);
}

polohov::Shape &polohov::CompositeShape::at(std::size_t index)
{
  if (index >= size_)
  {
    throw std::out_of_range("CompositeShape index is out of range");
  }
  return *shapes_[index];
}

const polohov::Shape &polohov::CompositeShape::at(std::size_t index) const
{
  if (index >= size_)
  {
    throw std::out_of_range("CompositeShape index is out of range");
  }
  return *shapes_[index];
}

polohov::Shape &polohov::CompositeShape::get(std::size_t index) noexcept
{
  return *shapes_[index];
}

const polohov::Shape &polohov::CompositeShape::get(std::size_t index) const noexcept
{
  return *shapes_[index];
}

void polohov::CompositeShape::remove(std::size_t index)
{
  if (index >= size_)
  {
    throw std::out_of_range("CompositeShape index is out of range");
  }

  Shape **new_shapes = nullptr;

  if (size_ > 1)
  {
    const std::size_t new_size = size_ - 1;
    new_shapes = new Shape *[new_size];
  }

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

void polohov::CompositeShape::dropFirst()
{
  if (!empty())
  {
    remove(0);
  }
}

void polohov::CompositeShape::dropLast()
{
  if (!empty())
  {
    remove(size_ - 1);
  }
}

void polohov::CompositeShape::clear() noexcept
{
  for (std::size_t i = 0; i < size_; ++i)
  {
    delete shapes_[i];
  }
  delete[] shapes_;
  shapes_ = nullptr;
  size_ = 0;
  capacity_ = 0;
}

std::size_t polohov::CompositeShape::size() const noexcept
{
  return size_;
}

bool polohov::CompositeShape::empty() const noexcept
{
  return size_ == 0;
}

void polohov::CompositeShape::insert(const Shape &shape, std::size_t index)
{
  if (index > size_)
  {
    throw std::out_of_range("Invalid index");
  }

  Shape *const shape_copy = shape.clone();

  if (size_ >= capacity_)
  {
    std::size_t new_capacity = 1;

    if (capacity_ != 0)
    {
      new_capacity = capacity_ * 2;
    }
    Shape **new_shapes = nullptr;

    try
    {
      new_shapes = new Shape *[new_capacity];
    }
    catch (...)
    {
      delete shape_copy;
      throw;
    }

    for (std::size_t i = 0; i < index; ++i)
    {
      new_shapes[i] = shapes_[i];
    }

    new_shapes[index] = shape_copy;

    for (std::size_t i = index; i < size_; ++i)
    {
      new_shapes[i + 1] = shapes_[i];
    }

    delete[] shapes_;
    shapes_ = new_shapes;
    capacity_ = new_capacity;
  }
  else
  {
    for (std::size_t i = size_; i > index; --i)
    {
      shapes_[i] = shapes_[i - 1];
    }

    shapes_[index] = shape_copy;
  }

  ++size_;
}
