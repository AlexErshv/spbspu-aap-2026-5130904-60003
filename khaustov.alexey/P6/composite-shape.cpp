#include "composite-shape.hpp"

#include <stdexcept>

namespace khaustov
{
  CompositeShape::CompositeShape():
    figures_(nullptr),
    size_(0)
  {}

  CompositeShape::~CompositeShape()
  {
    clear();
  }

  CompositeShape::CompositeShape(const CompositeShape& other):
    figures_(nullptr),
    size_(0)
  {
    if (other.size_ == 0)
    {
      return;
    }

    try
    {
      figures_ = new Shape*[other.size_];

      for (size_t i = 0; i < other.size_; ++i)
      {
        figures_[i] = other.figures_[i]->clone();
        size_ += 1;
      }
    }
    catch (...)
    {
      clear();
      throw;
    }
  }

  CompositeShape::CompositeShape(CompositeShape&& other) noexcept:
    figures_(other.figures_),
    size_(other.size_)
  {
    other.figures_ = nullptr;
    other.size_ = 0;
  }

  CompositeShape& CompositeShape::operator=(const CompositeShape& other)
  {
    if (this == &other)
    {
      return *this;
    }

    CompositeShape copy(other);

    Shape** const temp_figures = figures_;
    figures_ = copy.figures_;
    copy.figures_ = temp_figures;

    const size_t temp_size = size_;
    size_ = copy.size_;
    copy.size_ = temp_size;

    return *this;
  }

  CompositeShape& CompositeShape::operator=(CompositeShape&& other) noexcept
  {
    if (this == &other)
    {
      return *this;
    }

    clear();

    figures_ = other.figures_;
    size_ = other.size_;
    other.figures_ = nullptr;
    other.size_ = 0;

    return *this;
  }

  void CompositeShape::append(const Shape& figure)
  {
    add(figure, size_);
  }

  void CompositeShape::preappend(const Shape& figure)
  {
    add(figure, 0);
  }

  void CompositeShape::add(const Shape& figure, size_t position)
  {
    if (position > size_)
    {
      throw std::out_of_range("Incorrect position");
    }

    Shape* const copy = figure.clone();
    Shape** new_figures = nullptr;

    try
    {
      new_figures = new Shape*[size_ + 1];
    }
    catch (...)
    {
      delete copy;
      throw;
    }

    for (size_t i = 0; i < position; ++i)
    {
      new_figures[i] = figures_[i];
    }

    new_figures[position] = copy;

    for (size_t i = position; i < size_; ++i)
    {
      new_figures[i + 1] = figures_[i];
    }

    delete[] figures_;
    figures_ = new_figures;
    size_ += 1;
  }

  Shape& CompositeShape::first()
  {
    return at(0);
  }

  const Shape& CompositeShape::first() const
  {
    return at(0);
  }

  Shape& CompositeShape::last()
  {
    return at(size_ - 1);
  }

  const Shape& CompositeShape::last() const
  {
    return at(size_ - 1);
  }

  void CompositeShape::checkPosition(size_t position) const
  {
    if (position >= size_)
    {
      throw std::out_of_range("Incorrect position");
    }
  }

  Shape& CompositeShape::at(size_t position)
  {
    checkPosition(position);
    return *figures_[position];
  }

  const Shape& CompositeShape::at(size_t position) const
  {
    checkPosition(position);
    return *figures_[position];
  }

  Shape& CompositeShape::get(size_t position)
  {
    checkPosition(position);
    return *figures_[position];
  }

  const Shape& CompositeShape::get(size_t position) const
  {
    checkPosition(position);
    return *figures_[position];
  }

  void CompositeShape::remove(size_t position)
  {
    checkPosition(position);
    delete figures_[position];

    for (size_t i = position; i < size_ - 1; ++i)
    {
      figures_[i] = figures_[i + 1];
    }
    size_ -= 1;

    if (size_ == 0)
    {
      delete[] figures_;
      figures_ = nullptr;
    }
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
      delete figures_[i];
    }
    delete[] figures_;
    figures_ = nullptr;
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
}
