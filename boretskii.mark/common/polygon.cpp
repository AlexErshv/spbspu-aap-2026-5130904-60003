#include "polygon.hpp"
#include <stdexcept>
#include <cmath>

namespace boretskii
{
  constexpr double half = 2.0;

  Polygon::Polygon(const point_t* vertices, size_t vertices_count):
    vertices_(nullptr),
    vertices_count_(vertices_count),
    center_{}
  {
    if (vertices_count_ < 3)
    {
      throw std::invalid_argument("ERROR");
    }

    vertices_ = new point_t[vertices_count_];
    double sum_x = 0.0;
    double sum_y = 0.0;
    for (size_t i = 0; i < vertices_count_; ++i)
    {
      vertices_[i] = vertices[i];
      sum_x += vertices_[i].x;
      sum_y += vertices_[i].y;
    }
    center_.x = sum_x / vertices_count_;
    center_.y = sum_y / vertices_count_;
  }

  Polygon::Polygon(const Polygon& other):
    vertices_(new point_t[other.vertices_count_]),
    vertices_count_(other.vertices_count_),
    center_(other.center_)
  {
    for (size_t i = 0; i < vertices_count_; ++i)
    {
      vertices_[i] = other.vertices_[i];
    }
  }

  Polygon::Polygon(Polygon&& other) noexcept:
    vertices_(other.vertices_),
    vertices_count_(other.vertices_count_),
    center_(other.center_)
  {
    other.vertices_ = nullptr;
    other.vertices_count_ = 0;
  }

  Polygon::~Polygon()
  {
    delete[] vertices_;
  }

  Polygon& Polygon::operator=(const Polygon& other)
  {
    if (this != &other)
    {
      point_t* const new_vertices = new point_t[other.vertices_count_];
      for (size_t i = 0; i < other.vertices_count_; ++i)
      {
        new_vertices[i] = other.vertices_[i];
      }

      delete[] vertices_;

      vertices_ = new_vertices;
      vertices_count_ = other.vertices_count_;
      center_ = other.center_;
    }
    return *this;
  }

  Polygon& Polygon::operator=(Polygon&& other) noexcept
  {
    if (this != &other)
    {
      delete[] vertices_;
      vertices_ = other.vertices_;
      vertices_count_ = other.vertices_count_;
      center_ = other.center_;
      other.vertices_ = nullptr;
      other.vertices_count_ = 0;
    }
    return *this;
  }

  double Polygon::getArea() const
  {
    double area = 0.0;
    for (size_t i = 0; i < vertices_count_; ++i)
    {
      const size_t j = (i + 1) % vertices_count_;
      area += vertices_[i].x * vertices_[j].y - vertices_[j].x * vertices_[i].y;
    }
    return std::abs(area) / half;
  }

  Shape* Polygon::clone() const
  {
    return new Polygon(*this);
  }

  rectangle_t Polygon::getFrameRect() const
  {
    double min_x = vertices_[0].x;
    double max_x = vertices_[0].x;
    double min_y = vertices_[0].y;
    double max_y = vertices_[0].y;

    for (size_t i = 1; i < vertices_count_; ++i)
    {
      if (vertices_[i].x > max_x)
      {
        max_x = vertices_[i].x;
      }
      if (vertices_[i].x < min_x)
      {
        min_x = vertices_[i].x;
      }
      if (vertices_[i].y > max_y)
      {
        max_y = vertices_[i].y;
      }
      if (vertices_[i].y < min_y)
      {
        min_y = vertices_[i].y;
      }
    }

    const double width = max_x - min_x;
    const double height = max_y - min_y;
    const point_t pos = {(max_x + min_x) / half, (max_y + min_y) / half};

    return {width, height, pos};
  }

  void Polygon::move(const point_t& point)
  {
    const double dx = point.x - center_.x;
    const double dy = point.y - center_.y;
    move(dx, dy);
  }

  void Polygon::move(double dx, double dy)
  {
    for (size_t i = 0; i < vertices_count_; ++i)
    {
      vertices_[i].x += dx;
      vertices_[i].y += dy;
    }
    center_.x += dx;
    center_.y += dy;
  }

  void Polygon::scale(double k)
  {
    if (k <= 0)
    {
      throw std::invalid_argument("ERROR");
    }
    for (size_t i = 0; i < vertices_count_; ++i)
    {
      vertices_[i].x = center_.x + k * (vertices_[i].x - center_.x);
      vertices_[i].y = center_.y + k * (vertices_[i].y - center_.y);
    }
  }
}
