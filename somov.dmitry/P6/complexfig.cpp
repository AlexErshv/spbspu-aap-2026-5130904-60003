#include "../common/somov.hpp"
#include "complexfig.hpp"
#include <iostream>
#include <stdexcept>

namespace somov
{
  void Figure::checkPosition(size_t pos) const
  {
    if (pos >= k_ || k_ == 0)
    {
      throw std::out_of_range("ERROR: Position out of range!");
    }
  }

  Figure::Figure()
  {
    k_ = 0;
    shapes_ = nullptr;
  }

  Figure::Figure(const Figure& other):
    shapes_(nullptr),
    k_(0)
  {
    if (other.k_ == 0)
    {
      return;
    }
    shapes_ = new Shape*[other.k_];
    try
    {
      for (; k_ < other.k_; ++k_)
      {
        shapes_[k_] = other.shapes_[k_]->clone();
      }
    }
    catch (...)
    {
      clear();
      throw;
    }
  }

  Figure& Figure::operator=(const Figure& other)
  {
    if (this == &other)
    {
      return *this;
    }
    Figure new_fig(other);

    Shape** const temp = shapes_;
    shapes_ = new_fig.shapes_;
    new_fig.shapes_ = temp;

    const size_t temp_size = k_;
    k_ = new_fig.k_;
    new_fig.k_ = temp_size;

    return *this;
  }
  Figure::Figure(Figure&& other) noexcept:
    shapes_(other.shapes_),
    k_(other.k_)
  {
    other.shapes_ = nullptr;
    other.k_ = 0;
  }

  Figure& Figure::operator=(Figure&& other) noexcept
  {
    if (this != &other)
    {
      clear();
      std::swap(shapes_, other.shapes_);
      std::swap(k_, other.k_);
    }
    return *this;
  }

  Figure::~Figure()
  {
    clear();
  }

  void Figure::preappend(const Shape& other)
  {
    add(other, 0);
  }

  void Figure::append(const Shape& other)
  {
    add(other, k_);
  }

  void Figure::add(const Shape& other, size_t pos)
  {
    if (pos > k_)
    {
      throw std::out_of_range("ERROR: position must be >0 and <=k!");
    }

    Shape* const copy = other.clone();

    Shape** new_shapes = nullptr;
    try
    {
      new_shapes = new Shape*[k_ + 1];
    }
    catch (...)
    {
      delete copy;
      throw;
    }

    for (size_t i = 0; i < pos; ++i)
    {
      new_shapes[i] = shapes_[i];
    }
    new_shapes[pos] = copy;
    for (size_t i = pos; i < k_; ++i)
    {
      new_shapes[i + 1] = shapes_[i];
    }

    delete[] shapes_;
    shapes_ = new_shapes;
    k_++;
  }

  const Shape& Figure::last() const
  {
    return at(k_ - 1);
  }

  Shape& Figure::last()
  {
    return at(k_ - 1);
  }

  const Shape& Figure::first() const
  {
    return at(0);
  }

  Shape& Figure::first()
  {
    return at(0);
  }
  Shape& Figure::at(size_t pos)
  {
    checkPosition(pos);
    return *shapes_[pos];
  }

  const Shape& Figure::at(size_t pos) const
  {
    checkPosition(pos);
    return *shapes_[pos];
  }

  Shape& Figure::get(size_t pos) noexcept
  {
    return *shapes_[pos];
  }

  const Shape& Figure::get(size_t pos) const
  {
    return *shapes_[pos];
  }

  void Figure::remove(size_t pos)
  {
    checkPosition(pos);

    Shape** new_shapes = nullptr;
    if (k_ > 1)
    {
      new_shapes = new Shape*[k_ - 1];
    }

    for (size_t i = 0, j = 0; i < k_; ++i)
    {
      if (i != pos)
      {
        new_shapes[j++] = shapes_[i];
      }
    }

    delete shapes_[pos];
    shapes_[pos] = nullptr;
    delete[] shapes_;
    shapes_ = new_shapes;
    --k_;
  }

  void Figure::dropFirst()
  {
    remove(0);
  }

  void Figure::dropLast()
  {
    remove(k_ - 1);
  }

  void Figure::clear() noexcept
  {
    for (size_t i = 0; i < k_; ++i)
    {
      delete shapes_[i];
    }

    delete[] shapes_;
    shapes_ = nullptr;
    k_ = 0;
  }

  size_t Figure::size() const noexcept
  {
    return k_;
  }

  bool Figure::empty() const noexcept
  {
    return k_ == 0;
  }
}

void somov::scaleShapes(Figure& figure, const point_t& pos, double factor)
{
  for (size_t i = 0; i < figure.size(); ++i)
  {
    Shape& current_shape = figure.at(i);
    somov::scaleByDot(current_shape, pos, factor);
  }
}

void somov::printInformation(const Figure& figure)
{
  const std::size_t count = figure.size();
  if (count == 0)
  {
    throw std::invalid_argument("ERROR: No figures!");
  }

  const Shape** const shapes = new const Shape*[count];
  try
  {
    double all_areas = 0.0;

    for (std::size_t i = 0; i < count; ++i)
    {
      shapes[i] = &figure.at(i);
      const double area = shapes[i]->getArea();
      all_areas += area;

      std::cout << "Shape " << i + 1 << " area: " << area << "\n";
      printRectangle(shapes[i]->getFrameRect());
    }

    std::cout << "All area: " << all_areas << "\n";
    std::cout << "Common Frame rectangle: ";
    printRectangle(getBigFrameRect(shapes, count));
    std::cout << "\n";
  }
  catch (...)
  {
    delete[] shapes;
    throw;
  }

  delete[] shapes;
}
