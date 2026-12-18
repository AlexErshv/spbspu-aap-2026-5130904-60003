#include "composite-methods.hpp"
#include "../common/ellipse.hpp"
#include "../common/rectangle.hpp"
#include "../common/polygon.hpp"
#include <algorithm>
#include <cstddef>
#include <iostream>
#include <stdexcept>

namespace ivanova
{
  void scaleAroundPoint(Shape* shape, point_t center, double factor)
  {
    if (shape == nullptr || factor <= 0.0)
    {
      throw std::invalid_argument("Invalid arguments for scaling");
    }

    const point_t old_pos = shape->getFrameRect().pos;
    shape->move(center);
    const point_t new_pos = shape->getFrameRect().pos;
    shape->scale(factor);

    const double dx = factor * (old_pos.x - new_pos.x);
    const double dy = factor * (old_pos.y - new_pos.y);
    shape->move(dx, dy);
  }

  double getTotalArea(const CompositeShape& composite)
  {
    double sum = 0.0;
    for (std::size_t i = 0; i < composite.size(); ++i)
    {
      sum += composite.at(i).getArea();
    }
    return sum;
  }

  rectangle_t getTotalFrameRect(const CompositeShape& composite)
  {
    if (composite.empty())
    {
      throw std::invalid_argument("CompositeShape is empty");
    }

    const double two = 2.0;

    const rectangle_t first = composite.first().getFrameRect();
    double min_x = first.pos.x - first.width / two;
    double max_x = first.pos.x + first.width / two;
    double min_y = first.pos.y - first.height / two;
    double max_y = first.pos.y + first.height / two;

    for (std::size_t i = 1; i < composite.size(); ++i)
    {
      const rectangle_t r = composite.at(i).getFrameRect();
      min_x = std::min(min_x, r.pos.x - r.width / two);
      max_x = std::max(max_x, r.pos.x + r.width / two);
      min_y = std::min(min_y, r.pos.y - r.height / two);
      max_y = std::max(max_y, r.pos.y + r.height / two);
    }

    rectangle_t result;
    result.width = max_x - min_x;
    result.height = max_y - min_y;
    result.pos.x = (min_x + max_x) / two;
    result.pos.y = (min_y + max_y) / two;
    return result;
  }

  void printCompositeInfo(const CompositeShape& composite)
  {
    if (composite.empty())
    {
      throw std::invalid_argument("Error: composite is empty\n");
    }
    for (std::size_t i = 0; i < composite.size(); ++i)
    {
      const Shape& current = composite.at(i);
      const rectangle_t r = current.getFrameRect();
      std::cout << "Figure " << (i + 1) << ": area = " << current.getArea();
      std::cout << ", frame = (" << r.width << ", " << r.height;
      std::cout << ", pos = (" << r.pos.x << ", " << r.pos.y << "))\n";
    }

    const rectangle_t total = getTotalFrameRect(composite);
    std::cout << "Total area = " << getTotalArea(composite) << '\n';
    std::cout << "Total frame = (" << total.width << ", " << total.height;
    std::cout << ", pos = (" << total.pos.x << ", " << total.pos.y << "))\n";
  }

  void scaleCompositeAroundPoint(CompositeShape& composite, const point_t& center, double factor)
  {
    if (factor <= 0.0)
    {
      throw std::invalid_argument("Scale factor must be positive");
    }

    for (std::size_t i = 0; i < composite.size(); ++i)
    {
      scaleAroundPoint(&composite.at(i), center, factor);
    }
  }
}
