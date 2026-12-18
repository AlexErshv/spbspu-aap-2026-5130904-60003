#include "polygon.hpp"
#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace ivanova
{
  Polygon::Polygon(const Polygon& other):
    count_(other.count_),
    ptr_(new point_t[other.count_])
  {
    std::copy(other.ptr_, other.ptr_ + count_, ptr_);
  }

  Polygon::Polygon(Polygon&& other) noexcept:
    count_(other.count_),
    ptr_(other.ptr_)
  {
    other.count_ = 0;
    other.ptr_ = nullptr;
  }

  Polygon::Polygon(const point_t* ptr, size_t count):
    count_(count),
    ptr_(nullptr)
  {
    if (ptr == nullptr || count_ < 3)
    {
      throw std::invalid_argument("Invalid polygon");
    }

    try
    {
      ptr_ = new point_t[count_]{};

      for (size_t i = 0; i < count_; i++)
      {
        ptr_[i] = ptr[i];
      }
    }
    catch (const std::bad_alloc& e)
    {
      delete[] ptr_;
      ptr_ = nullptr;
      throw;
    }
  }

  Polygon::~Polygon()
  {
    delete[] ptr_;
  }

  Polygon& Polygon::operator=(const Polygon& other)
  {
    if (this != &other)
    {
      point_t* const new_ptr = new point_t[other.count_];
      std::copy(other.ptr_, other.ptr_ + other.count_, new_ptr);
      delete[] ptr_;
      ptr_ = new_ptr;
      count_ = other.count_;
    }
    return *this;
  }

  Polygon& Polygon::operator=(Polygon&& other) noexcept
  {
    if (this != &other)
    {
      delete[] ptr_;
      ptr_ = other.ptr_;
      count_ = other.count_;
      other.ptr_ = nullptr;
      other.count_ = 0;
    }
    return *this;
  }

  point_t Polygon::getCentroid() const
  {
    const double half = 0.5;
    const double six = 6.0;

    double signed_area = 0.0;
    double cx = 0.0;
    double cy = 0.0;

    for (size_t i = 0; i < count_; ++i)
    {
      const size_t next = (i + 1) % count_;
      const double cross = ptr_[i].x * ptr_[next].y - ptr_[next].x * ptr_[i].y;
      signed_area += cross;
      cx += (ptr_[i].x + ptr_[next].x) * cross;
      cy += (ptr_[i].y + ptr_[next].y) * cross;
    }

    signed_area *= half;
    if (std::abs(signed_area) == 0.0)
    {
      double sum_x = 0.0;
      double sum_y = 0.0;
      for (size_t i = 0; i < count_; ++i)
      {
        sum_x += ptr_[i].x;
        sum_y += ptr_[i].y;
      }
      const double size = static_cast< double >(count_);
      return {sum_x / size, sum_y / size};
    }

    const double factor = 1.0 / (six * signed_area);
    return {cx * factor, cy * factor};
  }

  double Polygon::getArea() const
  {
    const double half = 0.5;

    double total = 0.0;
    for (size_t i = 0; i < count_; i++)
    {
      const size_t next = (i + 1) % count_;
      total += ptr_[i].x * ptr_[next].y - ptr_[next].x * ptr_[i].y;
    }
    total *= half;
    return std::abs(total);
  }

  rectangle_t Polygon::getFrameRect() const
  {
    const double two = 2.0;

    double min_x = ptr_[0].x;
    double max_x = ptr_[0].x;
    double min_y = ptr_[0].y;
    double max_y = ptr_[0].y;

    for (size_t i = 1; i < count_; i++)
    {
      if (ptr_[i].x < min_x)
      {
        min_x = ptr_[i].x;
      }

      if (ptr_[i].x > max_x)
      {
        max_x = ptr_[i].x;
      }

      if (ptr_[i].y < min_y)
      {
        min_y = ptr_[i].y;
      }

      if (ptr_[i].y > max_y)
      {
        max_y = ptr_[i].y;
      }
    }

    const point_t center = {(max_x + min_x) / two, (max_y + min_y) / two};
    return {max_x - min_x, max_y - min_y, center};
  }

  void Polygon::move(const point_t& new_pos)
  {
    const point_t center = getCentroid();
    move(new_pos.x - center.x, new_pos.y - center.y);
  }

  void Polygon::move(double delta_x, double delta_y)
  {
    for (size_t i = 0; i < count_; i++)
    {
      ptr_[i].x += delta_x;
      ptr_[i].y += delta_y;
    }
  }

  void Polygon::scale(double factor)
  {
    if (factor <= 0)
    {
      throw std::invalid_argument("Scale factor must be positive");
    }

    const point_t center = getCentroid();

    for (size_t i = 0; i < count_; i++)
    {
      ptr_[i].x = center.x + (ptr_[i].x - center.x) * factor;
      ptr_[i].y = center.y + (ptr_[i].y - center.y) * factor;
    }
  }

  Shape* Polygon::clone() const
  {
    return new Polygon(*this);
  }
}
