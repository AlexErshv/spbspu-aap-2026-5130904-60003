#include "../common/ellipse.hpp"
#include "../common/rectangle.hpp"
#include "../common/square.hpp"
#include "../common/shape.hpp"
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

  rectangle_t getBigFrame(Shape *const shapes[], std::size_t count)
  {
    const rectangle_t first = shapes[0]->getFrameRect();

    double min_x = first.pos.x - first.width * half;
    double max_x = first.pos.x + first.width * half;
    double min_y = first.pos.y - first.height * half;
    double max_y = first.pos.y + first.height * half;

    for (std::size_t i = 1; i < count; ++i)
    {
      const rectangle_t frame = shapes[i]->getFrameRect();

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

  void printInfo(Shape *const shapes[], const char *const names[], std::size_t count)
  {
    double total_area = 0.0;

    for (std::size_t i = 0; i < count; ++i)
    {
      std::cout << names[i] << ":\n";

      const double area = shapes[i]->getArea();
      total_area += area;

      std::cout << "  Area: " << area << '\n';
      std::cout << "  Frame rectangle:\n";
      printFrameRect(shapes[i]->getFrameRect());
      std::cout << '\n';
    }

    std::cout << "Total area: " << total_area << '\n';
    std::cout << "Overall frame rectangle:\n";
    printFrameRect(getBigFrame(shapes, count));
  }

  void scaleShapes(Shape *const shapes[], std::size_t count, const point_t &point, double factor)
  {
    for (std::size_t i = 0; i < count; ++i)
    {
      const point_t old_pos = shapes[i]->getFrameRect().pos;

      const point_t new_pos = {point.x + (old_pos.x - point.x) * factor, point.y + (old_pos.y - point.y) * factor};

      shapes[i]->move(new_pos);
      shapes[i]->scale(factor);
    }
  }

}

int main()
{
  const std::size_t count = 3;

  polohov::Shape **const shapes = new polohov::Shape *[count]
  {
  };

  try
  {
    shapes[0] = new polohov::Rectangle(polohov::rectangle_parameters);

    shapes[1] = new polohov::Square(polohov::square_center, polohov::square_side);

    shapes[2] = new polohov::Ellipse(polohov::ellipse_center, polohov::ellipse_rad_x, polohov::ellipse_rad_y);
  }
  catch (...)
  {
    for (std::size_t i = 0; i < count; ++i)
    {
      delete shapes[i];
    }

    delete[] shapes;
    throw;
  }

  const char *names[] = {"Rectangle", "Square", "Ellipse"};

  std::cout << "=== BEFORE SCALING ===\n";
  polohov::printInfo(shapes, names, count);

  polohov::point_t point{};
  double factor = 0.0;

  std::cout << "Enter scaling point (x y) and factor: ";

  if (!(std::cin >> point.x >> point.y >> factor) || factor <= 0.0)
  {
    std::cerr << "Error: invalid scaling parameters\n";

    for (std::size_t i = 0; i < count; ++i)
    {
      delete shapes[i];
    }

    delete[] shapes;
    return 1;
  }

  polohov::scaleShapes(shapes, count, point, factor);

  std::cout << "=== AFTER SCALING ===\n";
  polohov::printInfo(shapes, names, count);

  for (std::size_t i = 0; i < count; ++i)
  {
    delete shapes[i];
  }

  delete[] shapes;

  return 0;
}
