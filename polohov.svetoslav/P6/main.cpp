#include "composite-shape.hpp"
#include "../common/ellipse.hpp"
#include "../common/rectangle.hpp"
#include "../common/square.hpp"
#include <cstddef>
#include <iostream>

namespace polohov
{
  constexpr double half = 0.5;

  constexpr rectangle_t rectangle_parameters = {4.0, 2.0, {1.0, 1.0}};
  constexpr point_t square_center = {-2.0, 1.0};
  constexpr double square_side = 3.0;
  constexpr point_t ellipse_center = {3.0, -1.0};
  constexpr double ellipse_rad_x = 2.0;
  constexpr double ellipse_rad_y = 1.0;

  rectangle_t getBigFrame(const CompositeShape &shapes)
  {
    if (shapes.empty())
    {
      return {0.0, 0.0, {0.0, 0.0}};
    }

    const rectangle_t first = shapes.first().getFrameRect();
    double min_x = first.pos.x - first.width * half;
    double max_x = first.pos.x + first.width * half;
    double min_y = first.pos.y - first.height * half;
    double max_y = first.pos.y + first.height * half;

    for (std::size_t i = 1; i < shapes.size(); ++i)
    {
      const rectangle_t frame = shapes.at(i).getFrameRect();
      const double left = frame.pos.x - frame.width * half;
      const double right = frame.pos.x + frame.width * half;
      const double bottom = frame.pos.y - frame.height * half;
      const double top = frame.pos.y + frame.height * half;

      if (left < min_x)
      {
        min_x = left;
      }
      if (right > max_x)
      {
        max_x = right;
      }
      if (bottom < min_y)
      {
        min_y = bottom;
      }
      if (top > max_y)
      {
        max_y = top;
      }
    }

    return {max_x - min_x, max_y - min_y, {(min_x + max_x) * half, (min_y + max_y) * half}};
  }

  void printFrameRect(const rectangle_t &frame)
  {
    std::cout << "  Width: " << frame.width << '\n';
    std::cout << "  Height: " << frame.height << '\n';
    std::cout << "  Center: (" << frame.pos.x << ", " << frame.pos.y << ")\n";
  }

  void printInfo(const CompositeShape &shapes, const char *const names[])
  {
    double total_area = 0.0;

    for (std::size_t i = 0; i < shapes.size(); ++i)
    {
      std::cout << names[i] << ":\n";
      const double area = shapes.at(i).getArea();
      total_area += area;

      std::cout << "  Area: " << area << '\n';
      std::cout << "  Frame rectangle:\n";
      printFrameRect(shapes.at(i).getFrameRect());
      std::cout << '\n';
    }

    std::cout << "Total area: " << total_area << '\n';
    std::cout << "Overall frame rectangle:\n";
    printFrameRect(getBigFrame(shapes));
  }

  void scaleShapes(CompositeShape &shapes, const point_t &point, double factor)
  {
    for (std::size_t i = 0; i < shapes.size(); ++i)
    {
      Shape &shape = shapes.at(i);
      const point_t old_pos = shape.getFrameRect().pos;
      const point_t new_pos = {point.x + (old_pos.x - point.x) * factor, point.y + (old_pos.y - point.y) * factor};

      shape.move(new_pos);
      shape.scale(factor);
    }
  }
}

int main()
{
  try
  {
    polohov::CompositeShape shapes;

    const polohov::Rectangle rectangle(polohov::rectangle_parameters);
    const polohov::Square square(polohov::square_center, polohov::square_side);
    const polohov::Ellipse ellipse(polohov::ellipse_center, polohov::ellipse_rad_x, polohov::ellipse_rad_y);

    shapes.append(rectangle);
    shapes.append(square);
    shapes.append(ellipse);

    const char *names[] = {"Rectangle", "Square", "Ellipse"};

    std::cout << "=== BEFORE SCALING ===\n";
    polohov::printInfo(shapes, names);

    polohov::point_t point{};
    double factor = 0.0;

    std::cout << "Enter scaling point (x y) and factor: ";

    if (!(std::cin >> point.x >> point.y >> factor) || factor <= 0.0)
    {
      std::cerr << "Error: invalid scaling parameters\n";
      return 1;
    }

    polohov::scaleShapes(shapes, point, factor);

    std::cout << "=== AFTER SCALING ===\n";
    polohov::printInfo(shapes, names);

    return 0;
  }
  catch (const std::exception &error)
  {
    std::cerr << "Error: " << error.what() << '\n';
    return 1;
  }
}
