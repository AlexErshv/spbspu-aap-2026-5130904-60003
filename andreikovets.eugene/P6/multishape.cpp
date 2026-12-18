#include "multishape.hpp"

#include <stdexcept>

andreikovets::MultiShape::MultiShape():
  shapes_(nullptr),
  count_(0)
{}

andreikovets::MultiShape::MultiShape(const MultiShape& other):
  shapes_(nullptr),
  count_(other.count_)
{
  if (count_ == 0)
  {
    return;
  }
  shapes_ = new Shape* [count_]
  {
  };
  for (size_t i = 0; i < count_; ++i)
  {
    try
    {
      shapes_[i] = other.shapes_[i]->copy();
    }
    catch (...)
    {
      clear();
      throw;
    }
  }
}

andreikovets::MultiShape::MultiShape(MultiShape&& other) noexcept:
  shapes_(other.shapes_),
  count_(other.count_)
{
  other.count_ = 0;
  other.shapes_ = nullptr;
}

andreikovets::MultiShape::~MultiShape()
{
  clear();
}

andreikovets::MultiShape& andreikovets::MultiShape::operator=(const MultiShape& other)
{
  if (this == &other)
  {
    return *this;
  }
  Shape** new_shapes = nullptr;
  if (other.count_ > 0)
  {
    new_shapes = new Shape* [other.count_]
    {
    };
  }
  for (size_t i = 0; i < other.count_; ++i)
  {
    try
    {
      new_shapes[i] = other.shapes_[i]->copy();
    }
    catch (...)
    {
      for (size_t j = 0; j < other.count_; ++j)
      {
        delete new_shapes[j];
      }
      delete[] new_shapes;
      throw;
    }
  }
  clear();
  shapes_ = new_shapes;
  count_ = other.count_;
  return *this;
}

andreikovets::MultiShape& andreikovets::MultiShape::operator=(MultiShape&& other) noexcept
{
  if (this == &other)
  {
    return *this;
  }
  clear();
  shapes_ = other.shapes_;
  count_ = other.count_;
  other.shapes_ = nullptr;
  other.count_ = 0;
  return *this;
}

void andreikovets::MultiShape::preappend(Shape* shape)
{
  add(shape, 0);
}

void andreikovets::MultiShape::append(Shape* shape)
{
  add(shape, count_);
}

void andreikovets::MultiShape::add(Shape* shape, size_t pos)
{
  if (shape == nullptr)
  {
    throw std::invalid_argument("Shape is nullptr");
  }
  if (pos > count_)
  {
    throw std::out_of_range("add index out of range");
  }
  Shape** const new_shapes = new Shape*[count_ + 1];
  for (size_t i = 0; i < pos; ++i)
  {
    new_shapes[i] = shapes_[i];
  }
  new_shapes[pos] = shape;
  for (size_t i = pos; i < count_; ++i)
  {
    new_shapes[i + 1] = shapes_[i];
  }
  delete[] shapes_;
  shapes_ = new_shapes;
  count_++;
}

andreikovets::Shape& andreikovets::MultiShape::first()
{
  if (empty())
  {
    throw std::out_of_range("Array is empty");
  }
  return *shapes_[0];
}

const andreikovets::Shape& andreikovets::MultiShape::first() const
{
  if (empty())
  {
    throw std::out_of_range("Array is empty");
  }
  return *shapes_[0];
}

andreikovets::Shape& andreikovets::MultiShape::last()
{
  if (empty())
  {
    throw std::out_of_range("Array is empty");
  }
  return *shapes_[count_ - 1];
}

const andreikovets::Shape& andreikovets::MultiShape::last() const
{
  if (empty())
  {
    throw std::out_of_range("Array is empty");
  }
  return *shapes_[count_ - 1];
}

andreikovets::Shape& andreikovets::MultiShape::at(size_t index)
{
  if (index >= count_)
  {
    throw std::out_of_range("at index out of range");
  }
  return *shapes_[index];
}

const andreikovets::Shape& andreikovets::MultiShape::at(size_t index) const
{
  if (index >= count_)
  {
    throw std::out_of_range("at index out of range");
  }
  return *shapes_[index];
}

andreikovets::Shape& andreikovets::MultiShape::get(size_t index)
{
  return *shapes_[index];
}

const andreikovets::Shape& andreikovets::MultiShape::get(size_t index) const
{
  return *shapes_[index];
}

void andreikovets::MultiShape::remove(size_t index)
{
  if (index >= count_)
  {
    throw std::out_of_range("remove index out of range");
  }
  if (count_ == 1)
  {
    clear();
    return;
  }
  Shape** const new_shapes = new Shape*[count_ - 1];
  for (size_t i = 0; i < index; ++i)
  {
    new_shapes[i] = shapes_[i];
  }
  for (size_t i = index + 1; i < count_; ++i)
  {
    new_shapes[i - 1] = shapes_[i];
  }
  delete shapes_[index];
  delete[] shapes_;
  shapes_ = new_shapes;
  count_--;
}

void andreikovets::MultiShape::dropFirst()
{
  remove(0);
}

void andreikovets::MultiShape::dropLast()
{
  if (empty())
  {
    throw std::out_of_range("Array is empty");
  }
  remove(count_ - 1);
}

void andreikovets::MultiShape::clear() noexcept
{
  for (size_t i = 0; i < count_; ++i)
  {
    delete shapes_[i];
  }
  delete[] shapes_;
  shapes_ = nullptr;
  count_ = 0;
}

size_t andreikovets::MultiShape::size() const noexcept
{
  return count_;
}

bool andreikovets::MultiShape::empty() const noexcept
{
  return count_ == 0;
}
