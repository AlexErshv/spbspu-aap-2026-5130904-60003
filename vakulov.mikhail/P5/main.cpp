#include <algorithm>
#include <cstddef>
#include <exception>
#include <iostream>

#include "../common/diamond.hpp"
#include "../common/rectangle.hpp"
#include "../common/rubber.hpp"

namespace vakulov
{
  bool read(point_t& pivot, double& mult);
  void scale(Shape* const shapes[], std::size_t count, const point_t& pivot, double mult);
  void print(const Shape* const shapes[], std::size_t count);
}

bool vakulov::read(point_t& pivot, double& mult)
{
  return (std::cin >> pivot.x >> pivot.y >> mult) && (mult > 0.0);
}

void vakulov::scale(Shape* const shapes[], const std::size_t count, const point_t& pivot, const double mult)
{
  for (std::size_t i = 0; i < count; i++)
  {
    Shape& shape = *shapes[i];
    const point_t old_pos = shape.getFrameRect().pos;
    const double x = pivot.x + (old_pos.x - pivot.x) * mult;
    const double y = pivot.y + (old_pos.y - pivot.y) * mult;

    shape.scale(mult);
    const point_t new_pos = shape.getFrameRect().pos;
    shape.move(x - new_pos.x, y - new_pos.y);
  }
}

void vakulov::print(const Shape* const shapes[], const std::size_t count)
{
  const double half = 0.5;
  const rectangle_t first = shapes[0]->getFrameRect();
  double left = first.pos.x - first.width * half;
  double right = first.pos.x + first.width * half;
  double bottom = first.pos.y - first.height * half;
  double top = first.pos.y + first.height * half;
  double total = 0.0;

  for (std::size_t i = 0; i < count; i++)
  {
    const double area = shapes[i]->getArea();
    const rectangle_t frame = shapes[i]->getFrameRect();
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
}

int main()
{
  const std::size_t count = 3;
  vakulov::Shape* shapes[count]{};
  int result = 0;
  try
  {
    const vakulov::point_t rect_center{1.0, 1.0};
    const double rect_width = 4.0;
    const double rect_height = 2.0;
    shapes[0] = new vakulov::Rectangle(rect_center, rect_width, rect_height);

    const vakulov::point_t diamond_center{-3.0, 2.0};
    const double horizontal_diagonal = 6.0;
    const double vertical_diagonal = 4.0;
    shapes[1] = new vakulov::Diamond(diamond_center, horizontal_diagonal, vertical_diagonal);

    const vakulov::point_t outer_center{4.0, -2.0};
    const vakulov::point_t inner_center{5.0, -2.0};
    const double outer_radius = 3.0;
    const double inner_radius = 1.0;
    shapes[2] = new vakulov::Rubber(outer_center, outer_radius, inner_center, inner_radius);

    std::cout << "before\n";
    vakulov::print(shapes, count);

    vakulov::point_t pivot{};
    double mult = 0.0;
    if (vakulov::read(pivot, mult))
    {
      vakulov::scale(shapes, count, pivot, mult);
      std::cout << "after\n";
      vakulov::print(shapes, count);
    }
    else
    {
      std::cerr << "inv input\n";
      result = 1;
    }
  }
  catch (const std::exception& e)
  {
    std::cerr << e.what() << '\n';
    result = 1;
  }

  for (const vakulov::Shape* const shape : shapes)
  {
    delete shape;
  }

  return result;
}
