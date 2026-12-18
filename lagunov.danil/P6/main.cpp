#include <iostream>
#include "composite-shape.hpp"
#include "../common/rectangle.hpp"
#include "../common/diamond.hpp"
#include "../common/ring.hpp"

namespace lagunov
{
  rectangle_t getTotalFrame(const CompositeShape& shapes);
  void printInfo(const CompositeShape& shapes);
  void scaleShapes(CompositeShape& shapes, const point_t& point, double ratio);
}

lagunov::rectangle_t lagunov::getTotalFrame(const CompositeShape& shapes)
{
  if (shapes.empty())
  {
    throw std::invalid_argument("ERROR: empty composite");
  }
  const double two = 2.0;
  const rectangle_t start_frame = shapes.first().getFrameRect();
  double min_x = start_frame.pos.x - start_frame.width / two;
  double max_x = start_frame.pos.x + start_frame.width / two;
  double min_y = start_frame.pos.y - start_frame.height / two;
  double max_y = start_frame.pos.y + start_frame.height / two;

  for (size_t i = 0; i < shapes.size(); ++i)
  {
    const Shape& shape = shapes.get(i);
    const rectangle_t current_frame = shape.getFrameRect();
    const double current_min_x = current_frame.pos.x - current_frame.width / two;
    const double current_max_x = current_frame.pos.x + current_frame.width / two;
    const double current_min_y = current_frame.pos.y - current_frame.height / two;
    const double current_max_y = current_frame.pos.y + current_frame.height / two;

    min_x = std::min(min_x, current_min_x);
    max_x = std::max(max_x, current_max_x);
    min_y = std::min(min_y, current_min_y);
    max_y = std::max(max_y, current_max_y);
  }

  const double total_width = max_x - min_x;
  const double total_height = max_y - min_y;
  const point_t frame_center = {min_x + total_width / two, min_y + total_height / two};
  return {total_width, total_height, frame_center};
}

void lagunov::printInfo(const CompositeShape& shapes)
{
  if (shapes.empty())
  {
    std::cout << "Empty composite\n";
    return;
  }
  double total_area = 0.0;
  for (size_t i = 0; i < shapes.size(); ++i)
  {
    const Shape& shape = shapes.get(i);
    const double area = shape.getArea();
    total_area += area;
    const rectangle_t frame = shape.getFrameRect();

    std::cout << "Shape " << (i + 1) << ":\n";
    std::cout << "Area " << area << "\n";
    std::cout << "Frame: width = " << frame.width;
    std::cout << ", height = " << frame.height;
    std::cout << ", center = (" << frame.pos.x << ", " << frame.pos.y << ")\n";
  }

  std::cout << "Total area: " << total_area << "\n";
  const rectangle_t total_frame = getTotalFrame(shapes);

  std::cout << "Total frame: width = " << total_frame.width;
  std::cout << ", height = " << total_frame.height;
  std::cout << ", center = (" << total_frame.pos.x << ", " << total_frame.pos.y << ")\n";
}

void lagunov::scaleShapes(CompositeShape& shapes, const point_t& point, double ratio)
{
  for (size_t i = 0; i < shapes.size(); ++i)
  {
    Shape& shape = shapes.get(i);
    const point_t pos = shape.getFrameRect().pos;
    shape.scale(ratio);
    const point_t new_pos{point.x + (pos.x - point.x) * ratio, point.y + (pos.y - point.y) * ratio};
    shape.move(new_pos);
  }
}

int main()
{
  try
  {
    lagunov::CompositeShape shapes;

    const double rect_width = 3.0;
    const double rect_height = 5.0;
    const lagunov::point_t rect_center{-3.0, 1.0};
    shapes.append(lagunov::Rectangle(rect_width, rect_height, rect_center));

    const double diamond_d1 = 5.0;
    const double diamond_d2 = 2.0;
    const lagunov::point_t diamond_center{5.0, 5.0};
    shapes.preappend(lagunov::Diamond(diamond_d1, diamond_d2, diamond_center));

    const double ring_r1 = 3.0;
    const double ring_r2 = 1.0;
    const lagunov::point_t ring_center{3.0, 2.0};
    shapes.add(1, lagunov::Ring(ring_r1, ring_r2, ring_center));

    std::cout << "Before scale:\n";
    lagunov::printInfo(shapes);

    std::cout << "Enter point coordinates and scale ratio: ";
    lagunov::point_t point{};
    double ratio = 0.0;

    if (!(std::cin >> point.x >> point.y >> ratio))
    {
      std::cerr << "ERROR: invalid arguments\n";

      return 1;
    }

    lagunov::scaleShapes(shapes, point, ratio);
    std::cout << "After scale:\n";
    lagunov::printInfo(shapes);
  }
  catch (const std::exception& e)
  {
    std::cerr << e.what() << '\n';
    return 2;
  }

  return 0;
}
