#include "../common/rectangle.hpp"
#include "../common/diamond.hpp"
#include "../common/ellipse.hpp"
#include <iostream>
#include <stdexcept>

namespace babushkina
{
  const double HALF = 0.5;

  void scaleShapes(Shape **shapes, size_t count, const point_t &point, double factor)
  {
    for (size_t i = 0; i < count; ++i)
    {
      const rectangle_t frame = shapes[i]->getFrameRect();
      const point_t old_center = frame.pos;
      const double new_x = point.x + factor * (old_center.x - point.x);
      const double new_y = point.y + factor * (old_center.y - point.y);
      const point_t new_center = {new_x, new_y};

      shapes[i]->move(new_center);
      shapes[i]->scale(factor);
    }
  }

  rectangle_t getTotalFrameRect(Shape **shapes, size_t count)
  {
    const rectangle_t first = shapes[0]->getFrameRect();

    double min_x = first.pos.x - first.width * HALF;
    double max_x = first.pos.x + first.width * HALF;
    double min_y = first.pos.y - first.height * HALF;
    double max_y = first.pos.y + first.height * HALF;

    for (size_t i = 1; i < count; ++i)
    {
      const rectangle_t frame = shapes[i]->getFrameRect();

      const double left = frame.pos.x - frame.width * HALF;
      const double right = frame.pos.x + frame.width * HALF;
      const double bottom = frame.pos.y - frame.height * HALF;
      const double top = frame.pos.y + frame.height * HALF;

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
    return {max_x - min_x, max_y - min_y, {(min_x + max_x) * HALF, (min_y + max_y) * HALF}};
  }

  void printShapes(Shape **shapes, size_t count)
  {
    double total_area = 0.0;

    for (size_t i = 0; i < count; ++i)
    {
      const double area = shapes[i]->getArea();
      const rectangle_t frame = shapes[i]->getFrameRect();

      total_area += area;

      std::cout << "Figure " << i + 1 << ":\n";
      std::cout << "Area: " << area << "\n";

      std::cout << "Frame rectangle: ";
      std::cout << "width: " << frame.width << ", height: " << frame.height;
      std::cout << ", center: (" << frame.pos.x << ", " << frame.pos.y << ")\n\n";
    }

    std::cout << "Total area: " << total_area << '\n';

    const rectangle_t total_frame = getTotalFrameRect(shapes, count);

    std::cout << "Total frame rectangle: ";
    std::cout << "width: " << total_frame.width << ", height: " << total_frame.height;
    std::cout << ", center: (" << total_frame.pos.x << ", " << total_frame.pos.y << ")\n";
  }

  void deleteShapes(Shape **shapes, size_t k)
  {
    for (size_t i = 0; i < k; i++)
    {
      delete shapes[i];
    }
  }
}

int main()
{
  const double rect_width = 3.0;
  const double rect_height = 9.0;
  const babushkina::point_t rect_pos = {10.0, 4.0};

  const double ell_r1 = 5.0;
  const double ell_r2 = 7.0;
  const babushkina::point_t ell_pos = {1.0, 6.0};

  const double dmnd_d1 = 11.0;
  const double dmnd_d2 = 2.0;
  const babushkina::point_t dmnd_pos = {-4.0, 8.0};

  const size_t CNT = 3;
  babushkina::Shape *shapes[CNT]{};
  try
  {
    shapes[0] = new babushkina::Rectangle(rect_width, rect_height, rect_pos);
    shapes[1] = new babushkina::Diamond(dmnd_d1, dmnd_d2, dmnd_pos);
    shapes[2] = new babushkina::Ellipse(ell_r1, ell_r2, ell_pos);

    std::cout << "Before scaling:\n";
    babushkina::printShapes(shapes, CNT);
  }
  catch (std::exception &e)
  {
    std::cerr << e.what() << "\n";
    babushkina::deleteShapes(shapes, CNT);
    return 1;
  }

  babushkina::point_t point{};
  std::cout << "Enter scaling point: ";
  if (!(std::cin >> point.x >> point.y))
  {
    std::cerr << "Error: wrong input\n";
    babushkina::deleteShapes(shapes, CNT);
    return 1;
  }

  double factor = 0;
  std::cout << "Enter scaling factor: ";
  if (!(std::cin >> factor))
  {
    std::cerr << "Error: wrong input\n";
    babushkina::deleteShapes(shapes, CNT);
    return 1;
  }

  try
  {
    babushkina::scaleShapes(shapes, CNT, point, factor);
  }
  catch (const std::exception &e)
  {
    std::cerr << e.what() << "\n";
    babushkina::deleteShapes(shapes, CNT);
    return 1;
  }

  std::cout << "After scaling:\n";
  babushkina::printShapes(shapes, CNT);
  babushkina::deleteShapes(shapes, CNT);
  return 0;
}
