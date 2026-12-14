#include "shape-utils.hpp"

#include <algorithm>
#include <iostream>

namespace sardanov
{
  namespace
  {
    const double koef = 0.5;
  }
}

void sardanov::scaleShape(Shape& shape, const point_t& point, double factor)
{
  const point_t before = shape.getFrameRect().pos;
  shape.move(point.x - before.x, point.y - before.y);
  shape.scale(factor);
  const point_t after = shape.getFrameRect().pos;
  const double dx = point.x + (factor * (before.x - point.x)) - after.x;
  const double dy = point.y + (factor * (before.y - point.y)) - after.y;
  shape.move(dx, dy);
}

sardanov::rectangle_t sardanov::uniteFrameRects(const rectangle_t& first, const rectangle_t& second)
{
  const double l = std::min(first.pos.x - (first.width * koef), second.pos.x - (second.width * koef));
  const double r = std::max(first.pos.x + (first.width * koef), second.pos.x + (second.width * koef));
  const double dw = std::min(first.pos.y - (first.height * koef), second.pos.y - (second.height * koef));
  const double up = std::max(first.pos.y + (first.height * koef), second.pos.y + (second.height * koef));
  return {r - l, up - dw, {(l + r) * koef, (dw + up) * koef}};
}

void sardanov::printFrameRect(const rectangle_t& frame)
{
  std::cout << "Width: " << frame.width << ", Height: " << frame.height;
  std::cout << ", Center: (" << frame.pos.x << ", " << frame.pos.y << ")\n";
}
