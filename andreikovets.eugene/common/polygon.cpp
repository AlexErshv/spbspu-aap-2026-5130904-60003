#include "polygon.hpp"

#include <algorithm>
#include <stdexcept>

andreikovets::Polygon::Polygon(const point_t* vertex, size_t count):
  vertex_(nullptr),
  count_(count)
{
  if ((count_ < 3) || (vertex == nullptr))
  {
    throw std::invalid_argument("Polygon must have more than 2 vertices");
  }
  vertex_ = new point_t[count_];
  for (size_t i = 0; i < count_; ++i)
  {
    vertex_[i] = vertex[i];
  }
  if (getArea() <= 0.0)
  {
    delete[] vertex_;
    throw std::invalid_argument("Polygon area must be positive");
  }
}

andreikovets::Polygon::Polygon(const Polygon& other):
  vertex_(nullptr),
  count_(other.count_)
{
  vertex_ = new point_t[count_];
  for (size_t i = 0; i < count_; ++i)
  {
    vertex_[i] = other.vertex_[i];
  }
}

andreikovets::Polygon::Polygon(Polygon&& other) noexcept:
  vertex_(other.vertex_),
  count_(other.count_)
{
  other.vertex_ = nullptr;
  other.count_ = 0;
}

andreikovets::Polygon& andreikovets::Polygon::operator=(const Polygon& other)
{
  if (this == &other)
  {
    return *this;
  }
  point_t* const new_vertex = new point_t[other.count_];
  for (size_t i = 0; i < other.count_; ++i)
  {
    new_vertex[i] = other.vertex_[i];
  }
  delete[] vertex_;
  vertex_ = new_vertex;
  count_ = other.count_;
  return *this;
}

andreikovets::Polygon& andreikovets::Polygon::operator=(Polygon&& other) noexcept
{
  if (this == &other)
  {
    return *this;
  }
  delete[] vertex_;
  vertex_ = other.vertex_;
  count_ = other.count_;
  other.vertex_ = nullptr;
  other.count_ = 0;
  return *this;
}

andreikovets::Polygon::~Polygon()
{
  delete[] vertex_;
}

double andreikovets::Polygon::getArea() const
{
  double area = 0.0;
  const double div_two = 2.0;
  for (size_t i = 0; i < count_; ++i)
  {
    const size_t j = (i + 1) % count_;
    area += vertex_[i].x * vertex_[j].y;
    area -= vertex_[i].y * vertex_[j].x;
  }
  if (area < 0.0)
  {
    return area / -div_two;
  }
  return area / div_two;
}

andreikovets::rectangle_t andreikovets::Polygon::getFrameRect() const
{
  double max_x = vertex_[0].x;
  double max_y = vertex_[0].y;
  double min_x = vertex_[0].x;
  double min_y = vertex_[0].y;
  const double div_two = 2.0;
  for (size_t i = 1; i < count_; ++i)
  {
    min_x = std::min(min_x, vertex_[i].x);
    max_x = std::max(max_x, vertex_[i].x);
    min_y = std::min(min_y, vertex_[i].y);
    max_y = std::max(max_y, vertex_[i].y);
  }
  const point_t rectPos{(min_x + max_x) / div_two, (min_y + max_y) / div_two};
  return {max_x - min_x, max_y - min_y, rectPos};
}

void andreikovets::Polygon::move(double add_x, double add_y)
{
  for (size_t i = 0; i < count_; ++i)
  {
    vertex_[i].x += add_x;
    vertex_[i].y += add_y;
  }
}

andreikovets::point_t andreikovets::Polygon::getPos() const
{
  double sign_area = 0.0;
  double px = 0.0;
  double py = 0.0;
  const double pos_coef = 3.0;
  for (size_t i = 0; i < count_; ++i)
  {
    const size_t j = (i + 1) % count_;
    const double temp = (vertex_[i].x * vertex_[j].y) - (vertex_[j].x * vertex_[i].y);
    sign_area += temp;
    px += (vertex_[i].x + vertex_[j].x) * temp;
    py += (vertex_[i].y + vertex_[j].y) * temp;
  }
  return {px / (pos_coef * sign_area), py / (pos_coef * sign_area)};
}

void andreikovets::Polygon::move(const point_t& new_pos)
{
  const point_t currentPos = getPos();
  const double dx = new_pos.x - currentPos.x;
  const double dy = new_pos.y - currentPos.y;
  move(dx, dy);
}

void andreikovets::Polygon::scaleShape(double factor)
{
  const point_t pos = getPos();
  for (size_t i = 0; i < count_; ++i)
  {
    vertex_[i].x = pos.x + (vertex_[i].x - pos.x) * factor;
    vertex_[i].y = pos.y + (vertex_[i].y - pos.y) * factor;
  }
}

andreikovets::Shape* andreikovets::Polygon::copy() const
{
  return new Polygon(*this);
}
