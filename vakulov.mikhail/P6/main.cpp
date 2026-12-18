#include <algorithm>
#include <cmath>
#include <cstddef>
#include <exception>
#include <iostream>

#include "composite-shape.hpp"
#include "../common/diamond.hpp"
#include "../common/rectangle.hpp"
#include "../common/rubber.hpp"

namespace vakulov
{
  bool read(point_t& pivot, double& mult);
  void scale(CompositeShape& shapes, const point_t& pivot, double mult);
  void print(const CompositeShape& shapes);
}

bool vakulov::read(point_t& pivot, double& mult)
{
  return (std::cin >> pivot.x >> pivot.y >> mult) && std::isfinite(mult) && (mult > 0.0);
}

void vakulov::scale(CompositeShape& shapes, const point_t& pivot, const double mult)
{
  for (std::size_t i = 0; i < shapes.size(); i++)
  {
    Shape& shape = shapes.get(i);
    const point_t old_pos = shape.getFrameRect().pos;
    const double x = pivot.x + (old_pos.x - pivot.x) * mult;
    const double y = pivot.y + (old_pos.y - pivot.y) * mult;

    shape.scale(mult);
    const point_t new_pos = shape.getFrameRect().pos;
    shape.move(x - new_pos.x, y - new_pos.y);
  }
}

void vakulov::print(const CompositeShape& shapes)
{
  const double half = 0.5;
  const rectangle_t first = shapes.first().getFrameRect();
  double left = first.pos.x - first.width * half;
  double right = first.pos.x + first.width * half;
  double bottom = first.pos.y - first.height * half;
  double top = first.pos.y + first.height * half;
  double total = 0.0;

  for (std::size_t i = 0; i < shapes.size(); i++)
  {
    const Shape& shape = shapes.get(i);
    const double area = shape.getArea();
    const rectangle_t frame = shape.getFrameRect();
    total += area;
    left = std::min(left, frame.pos.x - frame.width * half);
    right = std::max(right, frame.pos.x + frame.width * half);
    bottom = std::min(bottom, frame.pos.y - frame.height * half);
    top = std::max(top, frame.pos.y + frame.height * half);

    std::cout << i + 1 << " area: " << area << ", frame: (" << frame.pos.x << ", " << frame.pos.y << ") ("
              << frame.width << ", " << frame.height << ")\n";
  }

  const double width = right - left;
  const double height = top - bottom;
  const double x = left + width * half;
  const double y = bottom + height * half;
  std::cout << "total area: " << total << '\n';
  std::cout << "all frame: (" << x << ", " << y << ") (" << width << ", " << height << ")\n";
  if (!std::cout.flush())
  {
    throw std::ios_base::failure("output error");
  }
}

int main()
{
  try
  {
    vakulov::CompositeShape shapes;
    const vakulov::point_t rect_center{1.0, 1.0};
    const double rect_width = 4.0;
    const double rect_height = 2.0;
    shapes.append(vakulov::Rectangle(rect_center, rect_width, rect_height));

    const vakulov::point_t diamond_center{-3.0, 2.0};
    const double horizontal_diagonal = 6.0;
    const double vertical_diagonal = 4.0;
    shapes.append(vakulov::Diamond(diamond_center, horizontal_diagonal, vertical_diagonal));

    const vakulov::point_t outer_center{4.0, -2.0};
    const vakulov::point_t inner_center{5.0, -2.0};
    const double outer_radius = 3.0;
    const double inner_radius = 1.0;
    shapes.append(vakulov::Rubber(outer_center, outer_radius, inner_center, inner_radius));

    std::cout << "before\n";
    vakulov::print(shapes);

    vakulov::point_t pivot{};
    double mult = 0.0;
    if (!vakulov::read(pivot, mult))
    {
      std::cerr << "inv input\n";
      return 1;
    }

    vakulov::scale(shapes, pivot, mult);
    std::cout << "after\n";
    vakulov::print(shapes);
  }
  catch (const std::exception& e)
  {
    std::cerr << e.what() << '\n';
    const int internal_error = 2;
    return internal_error;
  }
}
