#include "composite-shape.hpp"

#include <stdexcept>
#include <utility>

vakulov::CompositeShape::CompositeShape(const CompositeShape& other)
{
  if (other.empty())
  {
    shapes_ = nullptr;
  }
  else
  {
    shapes_ = new Shape*[other.size_];
  }
  try
  {
    while (size_ < other.size_)
    {
      shapes_[size_] = other.get(size_).clone();
      ++size_;
    }
  }
  catch (...)
  {
    clear();
    throw;
  }
}

vakulov::CompositeShape::CompositeShape(CompositeShape&& other) noexcept:
  shapes_(other.shapes_),
  size_(other.size_)
{
  other.shapes_ = nullptr;
  other.size_ = 0;
}

vakulov::CompositeShape::~CompositeShape()
{
  clear();
}

vakulov::CompositeShape& vakulov::CompositeShape::operator=(const CompositeShape& other)
{
  if (this != &other)
  {
    CompositeShape copy(other);
    *this = std::move(copy);
  }
  return *this;
}

vakulov::CompositeShape& vakulov::CompositeShape::operator=(CompositeShape&& other) noexcept
{
  if (this != &other)
  {
    clear();
    shapes_ = other.shapes_;
    size_ = other.size_;
    other.shapes_ = nullptr;
    other.size_ = 0;
  }
  return *this;
}

void vakulov::CompositeShape::preappend(const Shape& shape)
{
  add(0, shape);
}

void vakulov::CompositeShape::append(const Shape& shape)
{
  add(size_, shape);
}

void vakulov::CompositeShape::add(const std::size_t index, const Shape& shape)
{
  if (index > size_)
  {
    throw std::out_of_range("inv insert index");
  }
  Shape** const next = new Shape*[size_ + 1];
  try
  {
    next[index] = shape.clone();
  }
  catch (...)
  {
    delete[] next;
    throw;
  }
  for (std::size_t i = 0; i < index; i++)
  {
    next[i] = shapes_[i];
  }
  for (std::size_t i = index; i < size_; i++)
  {
    next[i + 1] = shapes_[i];
  }
  delete[] shapes_;
  shapes_ = next;
  ++size_;
}

vakulov::Shape& vakulov::CompositeShape::first()
{
  return at(0);
}

const vakulov::Shape& vakulov::CompositeShape::first() const
{
  return at(0);
}

vakulov::Shape& vakulov::CompositeShape::last()
{
  return at(size_ - 1);
}

const vakulov::Shape& vakulov::CompositeShape::last() const
{
  return at(size_ - 1);
}

vakulov::Shape& vakulov::CompositeShape::at(const std::size_t index)
{
  if (index >= size_)
  {
    throw std::out_of_range("inv shape index");
  }
  return get(index);
}

const vakulov::Shape& vakulov::CompositeShape::at(const std::size_t index) const
{
  if (index >= size_)
  {
    throw std::out_of_range("inv shape index");
  }
  return get(index);
}

vakulov::Shape& vakulov::CompositeShape::get(const std::size_t index) noexcept
{
  return *shapes_[index];
}

const vakulov::Shape& vakulov::CompositeShape::get(const std::size_t index) const noexcept
{
  return *shapes_[index];
}

bool vakulov::CompositeShape::remove(const std::size_t index)
{
  if (index >= size_)
  {
    return false;
  }
  delete shapes_[index];
  for (std::size_t i = index; i + 1 < size_; i++)
  {
    shapes_[i] = shapes_[i + 1];
  }
  --size_;
  shapes_[size_] = nullptr;
  return true;
}

bool vakulov::CompositeShape::dropFirst()
{
  return remove(0);
}

bool vakulov::CompositeShape::dropLast()
{
  return !empty() && remove(size_ - 1);
}

void vakulov::CompositeShape::clear() noexcept
{
  for (std::size_t i = 0; i < size_; i++)
  {
    delete shapes_[i];
  }
  delete[] shapes_;
  shapes_ = nullptr;
  size_ = 0;
}

std::size_t vakulov::CompositeShape::size() const noexcept
{
  return size_;
}

bool vakulov::CompositeShape::empty() const noexcept
{
  return size_ == 0;
}
