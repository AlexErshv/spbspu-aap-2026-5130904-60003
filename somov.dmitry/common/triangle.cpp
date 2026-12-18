#include "triangle.hpp"

#include <cmath>
#include <stdexcept>

#include "somov.hpp"

namespace somov
{
  namespace
  {
    double getDistance(const point_t& p1, const point_t& p2)
    {
      const double dx = p1.x - p2.x;
      const double dy = p1.y - p2.y;
      return std::sqrt((dx * dx) + (dy * dy));
    }
  }

  Triangle::Triangle(point_t a, point_t b, point_t c):
    a_(a),
    b_(b),
    c_(c)
  {
    const double epsilon = 1e-9;
    const double doubledArea = ((b_.x - a_.x) * (c_.y - a_.y)) - ((b_.y - a_.y) * (c_.x - a_.x));
    if (std::abs(doubledArea) < epsilon)
    {
      throw std::invalid_argument("ERROR: Incorrect triangle!");
    }
  }

  Shape* Triangle::clone() const
  {
    return new Triangle(*this);
  }

  double Triangle::getArea() const
  {
    const double half = 0.5;
    const double sideAB = getDistance(a_, b_);
    const double sideAC = getDistance(a_, c_);
    const double sideBC = getDistance(b_, c_);

    const double p = (sideAB + sideAC + sideBC) * half;
    return std::sqrt(p * (p - sideAB) * (p - sideAC) * (p - sideBC));
  }

  rectangle_t Triangle::getFrameRect() const
  {
    const double half = 0.5;
    const double minX = findMin(a_.x, b_.x, c_.x);
    const double minY = findMin(a_.y, b_.y, c_.y);
    const double maxX = findMax(a_.x, b_.x, c_.x);
    const double maxY = findMax(a_.y, b_.y, c_.y);

    const double frameWidth = maxX - minX;
    const double frameHeight = maxY - minY;
    const double posX = minX + (frameWidth * half);
    const double posY = minY + (frameHeight * half);
    return {frameWidth, frameHeight, {posX, posY}};
  }

  void Triangle::move(const point_t& new_pos)
  {
    const point_t center = getFrameRect().pos;
    move(new_pos.x - center.x, new_pos.y - center.y);
  }

  void Triangle::move(double dx, double dy)
  {
    a_.x += dx;
    a_.y += dy;

    b_.x += dx;
    b_.y += dy;

    c_.x += dx;
    c_.y += dy;
  }

  void Triangle::scaleUnsafely(double factor)
  {
    const point_t center = getFrameRect().pos;
    a_.x = center.x + factor * (a_.x - center.x);
    a_.y = center.y + factor * (a_.y - center.y);
    b_.x = center.x + factor * (b_.x - center.x);
    b_.y = center.y + factor * (b_.y - center.y);
    c_.x = center.x + factor * (c_.x - center.x);
    c_.y = center.y + factor * (c_.y - center.y);
  }
}
