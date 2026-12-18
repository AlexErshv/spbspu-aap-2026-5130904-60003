#include "composite-shape.hpp"

#include <stdexcept>
#include <utility>

kovalenko::CompositeShape::CompositeShape() noexcept:
  shapes_(nullptr),
  size_(0)
{}

kovalenko::CompositeShape::CompositeShape(const CompositeShape& other):
  shapes_(new Shape*[other.size_]),
  size_(0)
{
  try {
    while (size_ < other.size_) {
      shapes_[size_] = other.shapes_[size_]->clone();
      ++size_;
    }
  } catch (...) {
    clear();
    throw;
  }
}

kovalenko::CompositeShape::CompositeShape(CompositeShape&& other) noexcept:
  shapes_(other.shapes_),
  size_(other.size_)
{
  other.shapes_ = nullptr;
  other.size_ = 0;
}

kovalenko::CompositeShape::~CompositeShape()
{
  clear();
}

kovalenko::CompositeShape& kovalenko::CompositeShape::operator=(const CompositeShape& other)
{
  CompositeShape copy(other);
  swap(copy);
  return *this;
}

kovalenko::CompositeShape& kovalenko::CompositeShape::operator=(CompositeShape&& other) noexcept
{
  CompositeShape moved(std::move(other));
  swap(moved);
  return *this;
}

void kovalenko::CompositeShape::preappend(Shape* shape)
{
  add(0, shape);
}

void kovalenko::CompositeShape::append(Shape* shape)
{
  add(size_, shape);
}

void kovalenko::CompositeShape::add(std::size_t index, Shape* shape)
{
  if (shape == nullptr) {
    throw std::invalid_argument("Shape must not be null");
  }
  Shape** new_shapes = nullptr;
  try {
    if (index > size_) {
      throw std::out_of_range("Shape index is out of range");
    }
    new_shapes = new Shape*[size_ + 1];
  } catch (...) {
    throw;
  }
  for (std::size_t i = 0; i < index; ++i) {
    new_shapes[i] = shapes_[i];
  }
  new_shapes[index] = shape;
  for (std::size_t i = index; i < size_; ++i) {
    new_shapes[i + 1] = shapes_[i];
  }
  delete[] shapes_;
  shapes_ = new_shapes;
  ++size_;
}

kovalenko::Shape& kovalenko::CompositeShape::first()
{
  if (empty()) {
    throw std::out_of_range("Composite shape is empty");
  }
  return *shapes_[0];
}

const kovalenko::Shape& kovalenko::CompositeShape::first() const
{
  if (empty()) {
    throw std::out_of_range("Composite shape is empty");
  }
  return *shapes_[0];
}

kovalenko::Shape& kovalenko::CompositeShape::last()
{
  if (empty()) {
    throw std::out_of_range("Composite shape is empty");
  }
  return *shapes_[size_ - 1];
}

const kovalenko::Shape& kovalenko::CompositeShape::last() const
{
  if (empty()) {
    throw std::out_of_range("Composite shape is empty");
  }
  return *shapes_[size_ - 1];
}

kovalenko::Shape& kovalenko::CompositeShape::get(std::size_t index) noexcept
{
  return *shapes_[index];
}

const kovalenko::Shape& kovalenko::CompositeShape::get(std::size_t index) const noexcept
{
  return *shapes_[index];
}

kovalenko::Shape& kovalenko::CompositeShape::at(std::size_t index)
{
  checkIndex(index);
  return *shapes_[index];
}

const kovalenko::Shape& kovalenko::CompositeShape::at(std::size_t index) const
{
  checkIndex(index);
  return *shapes_[index];
}

void kovalenko::CompositeShape::remove(std::size_t index)
{
  checkIndex(index);
  Shape* const removed = shapes_[index];
  for (std::size_t i = index + 1; i < size_; ++i) {
    shapes_[i - 1] = shapes_[i];
  }
  --size_;
  delete removed;
}

void kovalenko::CompositeShape::dropFirst()
{
  remove(0);
}

void kovalenko::CompositeShape::dropLast()
{
  if (empty()) {
    throw std::out_of_range("Composite shape is empty");
  }
  remove(size_ - 1);
}

void kovalenko::CompositeShape::clear() noexcept
{
  for (std::size_t i = 0; i < size_; ++i) {
    delete shapes_[i];
  }
  delete[] shapes_;
  shapes_ = nullptr;
  size_ = 0;
}

std::size_t kovalenko::CompositeShape::size() const noexcept
{
  return size_;
}

bool kovalenko::CompositeShape::empty() const noexcept
{
  return size_ == 0;
}

void kovalenko::CompositeShape::checkIndex(std::size_t index) const
{
  if (index >= size_) {
    throw std::out_of_range("Shape index is out of range");
  }
}

void kovalenko::CompositeShape::swap(CompositeShape& other) noexcept
{
  std::swap(shapes_, other.shapes_);
  std::swap(size_, other.size_);
}
