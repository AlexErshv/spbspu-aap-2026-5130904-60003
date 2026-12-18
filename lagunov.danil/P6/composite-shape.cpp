#include "composite-shape.hpp"

lagunov::CompositeShape::CompositeShape():
  shapes_{nullptr},
  size_{0},
  capacity_{0}
{}

lagunov::CompositeShape::CompositeShape(const CompositeShape& other):
  shapes_{nullptr},
  size_{0},
  capacity_{0}
{
  if (other.empty())
  {
    shapes_ = nullptr;
  }
  else
  {
    shapes_ = new Shape* [other.capacity_]
    {
    };
    capacity_ = other.capacity_;
  }

  try
  {
    for (size_t i = 0; i < other.size_; ++i)
    {
      shapes_[i] = other.shapes_[i]->clone();
      ++size_;
    }
  }
  catch (const std::exception& e)
  {
    clear();
    throw;
  }
}

lagunov::CompositeShape& lagunov::CompositeShape::operator=(const CompositeShape& other)
{
  if (this == &other)
  {
    return *this;
  }

  CompositeShape copy(other);
  *this = std::move(copy);

  return *this;
}

lagunov::CompositeShape::CompositeShape(CompositeShape&& other) noexcept:
  shapes_{other.shapes_},
  size_{other.size_},
  capacity_{other.capacity_}
{
  other.shapes_ = nullptr;
  other.size_ = 0;
  other.capacity_ = 0;
}

lagunov::CompositeShape& lagunov::CompositeShape::operator=(CompositeShape&& other) noexcept
{
  if (this == &other)
  {
    return *this;
  }

  clear();

  shapes_ = other.shapes_;
  size_ = other.size_;
  capacity_ = other.capacity_;
  other.shapes_ = nullptr;
  other.size_ = 0;
  other.capacity_ = 0;

  return *this;
}

lagunov::CompositeShape::~CompositeShape()
{
  clear();
}

void lagunov::CompositeShape::preappend(const lagunov::Shape& shape)
{
  add(0, shape);
}

void lagunov::CompositeShape::append(const lagunov::Shape& shape)
{
  add(size_, shape);
}

void lagunov::CompositeShape::add(size_t index, const lagunov::Shape& shape)
{
  if (index > size_)
  {
    throw std::out_of_range("ERROR: index is out of range");
  }

  if (size_ == capacity_)
  {
    if (capacity_ == 0)
    {
      ++capacity_;
    }
    else
    {
      capacity_ *= 2;
    }
    Shape** const newShapes = new Shape* [capacity_]
    {
    };

    try
    {
      newShapes[index] = shape.clone();
    }
    catch (const std::exception& e)
    {
      delete[] newShapes;
      throw;
    }

    for (size_t i = 0; i < index; i++)
    {
      newShapes[i] = shapes_[i];
    }
    for (size_t i = index; i < size_; i++)
    {
      newShapes[i + 1] = shapes_[i];
    }

    delete[] shapes_;
    shapes_ = newShapes;
    ++size_;
  }
  else
  {
    for (size_t i = size_; i > index; --i)
    {
      shapes_[i] = shapes_[i - 1];
    }
    try
    {
      shapes_[index] = shape.clone();
    }
    catch (const std::exception& e)
    {
      throw;
    }
    ++size_;
  }
}

lagunov::Shape& lagunov::CompositeShape::first()
{
  return at(0);
}

const lagunov::Shape& lagunov::CompositeShape::first() const
{
  return at(0);
}

lagunov::Shape& lagunov::CompositeShape::last()
{
  return at(size_ - 1);
}

const lagunov::Shape& lagunov::CompositeShape::last() const
{
  return at(size_ - 1);
}

lagunov::Shape& lagunov::CompositeShape::at(size_t index)
{
  if (index >= size_ || empty())
  {
    throw std::out_of_range("ERROR: index is out of range");
  }

  return get(index);
}

const lagunov::Shape& lagunov::CompositeShape::at(size_t index) const
{
  if (index >= size_ || empty())
  {
    throw std::out_of_range("ERROR: index is out of range");
  }

  return get(index);
}

lagunov::Shape& lagunov::CompositeShape::get(size_t index) noexcept
{
  return *shapes_[index];
}

const lagunov::Shape& lagunov::CompositeShape::get(size_t index) const noexcept
{
  return *shapes_[index];
}

void lagunov::CompositeShape::remove(size_t index)
{
  if (index >= size_ || empty())
  {
    throw std::out_of_range("ERROR: index is out of range");
  }

  delete shapes_[index];

  for (size_t i = index; i < size_ - 1; ++i)
  {
    shapes_[i] = shapes_[i + 1];
  }

  --size_;
  shapes_[size_] = nullptr;
}

void lagunov::CompositeShape::dropFirst()
{
  remove(0);
}

void lagunov::CompositeShape::dropLast()
{
  remove(size_ - 1);
}

void lagunov::CompositeShape::clear() noexcept
{
  for (size_t i = 0; i < size_; i++)
  {
    delete shapes_[i];
  }

  delete[] shapes_;
  shapes_ = nullptr;
  size_ = 0;
  capacity_ = 0;
}

size_t lagunov::CompositeShape::size() const noexcept
{
  return size_;
}

bool lagunov::CompositeShape::empty() const noexcept
{
  return size_ == 0;
}
