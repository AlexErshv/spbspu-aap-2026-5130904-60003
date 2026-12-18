#include "composite-shape.hpp"
#include <cstddef>
#include <stdexcept>
namespace zhukovskaya
{
  void CompositeShape::clear() noexcept
  {
    for (size_t i = 0; i < cnt_; ++i)
    {
      delete shapes_[i];
    }
    delete[] shapes_;
    shapes_ = nullptr;
    cnt_ = 0;
  }
  CompositeShape::CompositeShape():
    shapes_(nullptr),
    cnt_(0)
  {}

  CompositeShape::~CompositeShape()
  {
    for (size_t i = 0; i < cnt_; ++i)
    {
      delete shapes_[i];
    }
    delete[] shapes_;
  }
  CompositeShape::CompositeShape(const CompositeShape& other):
    shapes_(other.cnt_ == 0 ? nullptr : new Shape*[other.cnt_]),
    cnt_(0)
  {
    try
    {
      for (size_t i = 0; i < other.cnt_; ++i)
      {
        shapes_[i] = other.shapes_[i]->copy();
        cnt_++;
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
    cnt_(other.cnt_)
  {
    other.shapes_ = nullptr;
    other.cnt_ = 0;
  }

  CompositeShape& CompositeShape::operator=(const CompositeShape& other)
  {
    if (this == &other)
    {
      return *this;
    }
    CompositeShape temp(other);
    Shape** const temp_sh = shapes_;
    shapes_ = temp.shapes_;
    temp.shapes_ = temp_sh;
    const size_t temp_cnt = cnt_;
    cnt_ = temp.cnt_;
    temp.cnt_ = temp_cnt;
    return *this;
  }

  CompositeShape& CompositeShape::operator=(CompositeShape&& other) noexcept
  {
    if (this == &other)
    {
      return *this;
    }
    clear();

    shapes_ = other.shapes_;
    cnt_ = other.cnt_;

    other.shapes_ = nullptr;
    other.cnt_ = 0;
    return *this;
  }

  void CompositeShape::append(Shape* shape)
  {
    if (shape == nullptr)
    {
      throw std::invalid_argument("the shape is nullptr");
    }
    Shape** const new_arr = new Shape*[cnt_ + 1];
    for (size_t i = 0; i < cnt_; ++i)
    {
      new_arr[i] = shapes_[i];
    }
    new_arr[cnt_] = shape;
    cnt_++;

    delete[] shapes_;
    shapes_ = new_arr;
  }

  void CompositeShape::preappend(Shape* shape)
  {
    if (shape == nullptr)
    {
      throw std::invalid_argument("the shape is nullptr");
    }
    Shape** const new_arr = new Shape*[cnt_ + 1];
    for (size_t i = 0; i < cnt_; ++i)
    {
      new_arr[i + 1] = shapes_[i];
    }
    new_arr[0] = shape;
    cnt_++;
    delete[] shapes_;
    shapes_ = new_arr;
  }

  void CompositeShape::add(size_t ind, Shape* shape)
  {
    if (shape == nullptr)
    {
      throw std::invalid_argument("the shape is nullptr");
    }
    if (ind > cnt_)
    {
      throw std::out_of_range("the index is out of range of array, must be < cnt_");
    }
    Shape** const new_arr = new Shape*[cnt_ + 1];
    for (size_t i = 0; i < ind; ++i)
    {
      new_arr[i] = shapes_[i];
    }
    new_arr[ind] = shape;
    for (size_t i = ind; i < cnt_; ++i)
    {
      new_arr[i + 1] = shapes_[i];
    }
    delete[] shapes_;
    cnt_++;
    shapes_ = new_arr;
  }

  void CompositeShape::remove(size_t ind)
  {
    if (ind >= cnt_)
    {
      throw std::out_of_range("the index is out of range of array, must be < cnt_");
    }
    if (cnt_ == 1)
    {
      clear();
      return;
    }

    Shape** const new_arr = new Shape*[cnt_ - 1];
    for (size_t i = 0; i < ind; ++i)
    {
      new_arr[i] = shapes_[i];
    }
    for (size_t i = ind + 1; i < cnt_; ++i)
    {
      new_arr[i - 1] = shapes_[i];
    }
    delete shapes_[ind];
    delete[] shapes_;
    shapes_ = new_arr;
    cnt_--;
  }

  void CompositeShape::dropFirst()
  {
    if (cnt_ == 0)
    {
      throw std::out_of_range("the array is already empty");
    }
    if (cnt_ == 1)
    {
      clear();
      return;
    }

    Shape** const new_arr = new Shape*[cnt_ - 1];
    for (size_t i = 0; i < cnt_ - 1; ++i)
    {
      new_arr[i] = shapes_[i + 1];
    }
    delete shapes_[0];
    delete[] shapes_;
    shapes_ = new_arr;
    cnt_--;
  }

  void CompositeShape::dropLast()
  {
    if (cnt_ == 0)
    {
      throw std::out_of_range("the array is already empty");
    }
    if (cnt_ == 1)
    {
      delete shapes_[0];
      delete[] shapes_;
      cnt_ = 0;
      shapes_ = nullptr;
      return;
    }
    Shape** const new_arr = new Shape*[cnt_ - 1];
    for (size_t i = 0; i < cnt_ - 1; ++i)
    {
      new_arr[i] = shapes_[i];
    }
    delete shapes_[cnt_ - 1];
    delete[] shapes_;
    shapes_ = new_arr;
    cnt_--;
  }

  Shape& CompositeShape::last()
  {
    return *shapes_[cnt_ - 1];
  }

  const Shape& CompositeShape::last() const
  {
    return *shapes_[cnt_ - 1];
  }

  Shape& CompositeShape::first()
  {
    return *shapes_[0];
  }

  const Shape& CompositeShape::first() const
  {
    return *shapes_[0];
  }

  Shape& CompositeShape::get(size_t ind)
  {
    if (ind >= cnt_)
    {
      throw std::out_of_range("the index is out of range if array? must be < cnt_");
    }
    return *shapes_[ind];
  }

  const Shape& CompositeShape::get(size_t ind) const
  {
    if (ind >= cnt_)
    {
      throw std::out_of_range("the index is out of range if array, must be < cnt_");
    }
    return *shapes_[ind];
  }

  Shape& CompositeShape::at(size_t ind) noexcept
  {
    return *shapes_[ind];
  }

  const Shape& CompositeShape::at(size_t ind) const noexcept
  {
    return *shapes_[ind];
  }

  size_t CompositeShape::size() const noexcept
  {
    return cnt_;
  }

  bool CompositeShape::empty() const noexcept
  {
    return cnt_ == 0;
  }
}
