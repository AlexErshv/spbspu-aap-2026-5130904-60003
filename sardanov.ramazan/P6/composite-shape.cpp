#include "composite-shape.hpp"

#include <stdexcept>

namespace sardanov
{
  namespace
  {
    void destroyShapes(Shape** shapes, std::size_t size) noexcept
    {
      for (std::size_t i = 0; i < size; ++i)
      {
        delete shapes[i];
      }
      delete[] shapes;
    }
  }
}

sardanov::CompositeShape::CompositeShape():
  shapes_(nullptr),
  size_(0)
{}

sardanov::CompositeShape::CompositeShape(const CompositeShape& other):
  shapes_(nullptr),
  size_(0)
{
  if (other.size_ != 0)
  {
    Shape** const copy = new Shape*[other.size_];
    std::size_t count = 0;
    try
    {
      for (; count < other.size_; ++count)
      {
        copy[count] = other.shapes_[count]->clone();
      }
    }
    catch (...)
    {
      destroyShapes(copy, count);
      throw;
    }
    shapes_ = copy;
    size_ = other.size_;
  }
}

sardanov::CompositeShape::CompositeShape(CompositeShape&& other) noexcept:
  shapes_(other.shapes_),
  size_(other.size_)
{
  other.shapes_ = nullptr;
  other.size_ = 0;
}

sardanov::CompositeShape::~CompositeShape()
{
  destroyShapes(shapes_, size_);
}

sardanov::CompositeShape& sardanov::CompositeShape::operator=(const CompositeShape& other)
{
  CompositeShape copy(other);
  swap(copy);
  return *this;
}

sardanov::CompositeShape& sardanov::CompositeShape::operator=(CompositeShape&& other) noexcept
{
  if (this != &other)
  {
    clear();
    swap(other);
  }
  return *this;
}

void sardanov::CompositeShape::preappend(Shape* shape)
{
  add(0, shape);
}

void sardanov::CompositeShape::append(Shape* shape)
{
  add(size_, shape);
}

void sardanov::CompositeShape::add(std::size_t index, Shape* shape)
{
  if (shape == nullptr)
  {
    throw std::invalid_argument("Shape must not be null");
  }
  if (index > size_)
  {
    throw std::out_of_range("Index is out of range");
  }
  Shape** const next = new Shape*[size_ + 1];
  for (std::size_t i = 0; i < index; ++i)
  {
    next[i] = shapes_[i];
  }
  next[index] = shape;
  for (std::size_t i = index; i < size_; ++i)
  {
    next[i + 1] = shapes_[i];
  }
  delete[] shapes_;
  shapes_ = next;
  size_ = size_ + 1;
}

sardanov::Shape& sardanov::CompositeShape::first()
{
  return at(0);
}

const sardanov::Shape& sardanov::CompositeShape::first() const
{
  return at(0);
}

sardanov::Shape& sardanov::CompositeShape::last()
{
  return at(size_ - 1);
}

const sardanov::Shape& sardanov::CompositeShape::last() const
{
  return at(size_ - 1);
}

sardanov::Shape& sardanov::CompositeShape::at(std::size_t index)
{
  if (index >= size_)
  {
    throw std::out_of_range("Index is out of range");
  }
  return *shapes_[index];
}

const sardanov::Shape& sardanov::CompositeShape::at(std::size_t index) const
{
  if (index >= size_)
  {
    throw std::out_of_range("Index is out of range");
  }
  return *shapes_[index];
}

sardanov::Shape& sardanov::CompositeShape::get(std::size_t index) noexcept
{
  return *shapes_[index];
}

const sardanov::Shape& sardanov::CompositeShape::get(std::size_t index) const noexcept
{
  return *shapes_[index];
}

void sardanov::CompositeShape::remove(std::size_t index)
{
  if (index >= size_)
  {
    throw std::out_of_range("Index is out of range");
  }
  delete shapes_[index];
  for (std::size_t i = index + 1; i < size_; ++i)
  {
    shapes_[i - 1] = shapes_[i];
  }
  size_ = size_ - 1;
  if (size_ == 0)
  {
    delete[] shapes_;
    shapes_ = nullptr;
  }
}

void sardanov::CompositeShape::dropFirst()
{
  remove(0);
}

void sardanov::CompositeShape::dropLast()
{
  remove(size_ - 1);
}

void sardanov::CompositeShape::clear() noexcept
{
  destroyShapes(shapes_, size_);
  shapes_ = nullptr;
  size_ = 0;
}

std::size_t sardanov::CompositeShape::size() const noexcept
{
  return size_;
}

bool sardanov::CompositeShape::empty() const noexcept
{
  return size_ == 0;
}

void sardanov::CompositeShape::swap(CompositeShape& other) noexcept
{
  Shape** const shapes = shapes_;
  const std::size_t size = size_;
  shapes_ = other.shapes_;
  size_ = other.size_;
  other.shapes_ = shapes;
  other.size_ = size;
}
