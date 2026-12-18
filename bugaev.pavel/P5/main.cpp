#include <cstddef>
#include <iostream>
#include <new>
#include <stdexcept>

#include "base-types.hpp"
#include "concave.hpp"
#include "rectangle.hpp"
#include "ring.hpp"
#include "shape.hpp"

namespace bugaev
{
  const int bad_input_code = 1;
  const int memory_error_code = 2;
  const std::size_t shapes_count = 3;

  const point_t rect_center = {1.0, 1.0};
  const double rect_width = 4.0;
  const double rect_height = 2.0;

  const point_t ring_center = {0.0, 0.0};
  const double ring_outer_radius = 5.0;
  const double ring_inner_radius = 2.0;

  const point_t concave_a = {0.0, 0.0};
  const point_t concave_b = {6.0, 0.0};
  const point_t concave_c = {3.0, 6.0};
  const point_t concave_d = {3.0, 2.0};

  static void printFrame(const rectangle_t &frame)
  {
    std::cout << "center (" << frame.pos.x << ", " << frame.pos.y << "), ";
    std::cout << "width " << frame.width << ", height " << frame.height << '\n';
  }

  static rectangle_t getTotalFrame(Shape **shapes, std::size_t count)
  {
    const rectangle_t first = shapes[0]->getFrameRect();
    double left = first.pos.x - (first.width * half);
    double right = first.pos.x + (first.width * half);
    double bottom = first.pos.y - (first.height * half);
    double top = first.pos.y + (first.height * half);
    for (std::size_t i = 0; i < count; ++i)
    {
      const rectangle_t frame = shapes[i]->getFrameRect();
      if (frame.pos.x - (frame.width * half) < left)
      {
        left = frame.pos.x - (frame.width * half);
      }
      if (frame.pos.x + (frame.width * half) > right)
      {
        right = frame.pos.x + (frame.width * half);
      }
      if (frame.pos.y - (frame.height * half) < bottom)
      {
        bottom = frame.pos.y - (frame.height * half);
      }
      if (frame.pos.y + (frame.height * half) > top)
      {
        top = frame.pos.y + (frame.height * half);
      }
    }
    return {right - left, top - bottom, {(left + right) * half, (bottom + top) * half}};
  }

  static void printShapes(Shape **shapes, std::size_t count)
  {
    double total_area = 0.0;
    for (std::size_t i = 0; i < count; ++i)
    {
      const double area = shapes[i]->getArea();
      total_area += area;
      std::cout << "Shape [" << i << "]: area " << area << ", frame: ";
      printFrame(shapes[i]->getFrameRect());
    }
    std::cout << "Total area: " << total_area << '\n';
    std::cout << "Total frame: ";
    printFrame(getTotalFrame(shapes, count));
  }

  static void scaleAll(Shape **shapes, std::size_t count, const point_t &center, double factor)
  {
    for (std::size_t i = 0; i < count; ++i)
    {
      const point_t before = shapes[i]->getFrameRect().pos;
      shapes[i]->move(center);
      const point_t after = shapes[i]->getFrameRect().pos;
      shapes[i]->scale(factor);
      shapes[i]->move(factor * (before.x - after.x), factor * (before.y - after.y));
    }
  }

  static void deleteShapes(Shape **shapes, std::size_t count)
  {
    for (std::size_t i = 0; i < count; ++i)
    {
      delete shapes[i];
    }
  }
}

int main()
{
  bugaev::Shape *shapes[bugaev::shapes_count] = {};
  int code = 0;
  try
  {
    shapes[0] = new bugaev::Rectangle(bugaev::rect_center, bugaev::rect_width, bugaev::rect_height);
    shapes[1] = new bugaev::Ring(bugaev::ring_center, bugaev::ring_outer_radius, bugaev::ring_inner_radius);
    shapes[2] = new bugaev::Concave(bugaev::concave_a, bugaev::concave_b, bugaev::concave_c, bugaev::concave_d);

    std::cout << "Before scaling:\n";
    bugaev::printShapes(shapes, bugaev::shapes_count);

    std::cout << "Enter x y of scaling point and scale factor:\n";
    bugaev::point_t center = {0.0, 0.0};
    double factor = 0.0;
    if (!(std::cin >> center.x >> center.y >> factor))
    {
      throw std::invalid_argument("invalid input");
    }
    bugaev::scaleAll(shapes, bugaev::shapes_count, center, factor);

    std::cout << "After scaling:\n";
    bugaev::printShapes(shapes, bugaev::shapes_count);
  }
  catch (const std::bad_alloc &)
  {
    std::cerr << "Error: not enough memory\n";
    code = bugaev::memory_error_code;
  }
  catch (const std::invalid_argument &error)
  {
    std::cerr << "Error: " << error.what() << '\n';
    code = bugaev::bad_input_code;
  }
  bugaev::deleteShapes(shapes, bugaev::shapes_count);
  return code;
}
