#include <cstddef>
#include <exception>
#include <iostream>
#include <stdexcept>
#include "base-types.hpp"
#include "diamond.hpp"
#include "rectangle.hpp"
#include "ring.hpp"
#include "shape.hpp"

namespace ovsyannikov
{
  void runDemo(Shape * const * shapes, std::size_t count);
  void scaleShapes(Shape * const * shapes, std::size_t count, const point_t & pivot, double factor);
  void printShapes(std::ostream & out, const Shape * const * shapes, std::size_t count);
  void printFrame(std::ostream & out, const rectangle_t & frame);
}

int main()
{
  const ovsyannikov::rectangle_t rect_data{4.0, 2.0, {-2.0, 1.0}};
  const ovsyannikov::point_t ring_pos{3.0, 0.0};
  const double inner_radius = 1.0;
  const double outer_radius = 3.0;
  const ovsyannikov::point_t diamond_pos{0.0, -4.0};
  const double horizontal = 6.0;
  const double vertical = 4.0;
  const std::size_t count = 3;
  ovsyannikov::Shape * shapes[count]{};
  int result = 0;
  try
  {
    shapes[0] = new ovsyannikov::Rectangle(rect_data);
    shapes[1] = new ovsyannikov::Ring(ring_pos, inner_radius, outer_radius);
    shapes[2] = new ovsyannikov::Diamond(diamond_pos, horizontal, vertical);
    ovsyannikov::runDemo(shapes, count);
  }
  catch (const std::invalid_argument & error)
  {
    std::cerr << error.what() << '\n';
    result = 1;
  }
  catch (const std::exception & error)
  {
    std::cerr << error.what() << '\n';
    result = 2;
  }
  for (const ovsyannikov::Shape * const shape : shapes)
  {
    delete shape;
  }
  return result;
}

void ovsyannikov::runDemo(Shape * const * shapes, std::size_t count)
{
  std::cout << "Before scaling\n";
  printShapes(std::cout, shapes, count);

  point_t pivot{};
  double factor = 0.0;
  if (!(std::cin >> pivot.x >> pivot.y >> factor))
  {
    throw std::invalid_argument("Enter two coordinates and a positive scale factor");
  }

  scaleShapes(shapes, count, pivot, factor);
  std::cout << "After scaling\n";
  printShapes(std::cout, shapes, count);
}

void ovsyannikov::scaleShapes(Shape * const * shapes, std::size_t count, const point_t & pivot, double factor)
{
  for (std::size_t i = 0; i < count; ++i)
  {
    Shape & shape = *shapes[i];
    const point_t center = shape.getFrameRect().pos;
    shape.scale(factor);
    const double dx = (center.x - pivot.x) * (factor - 1.0);
    const double dy = (center.y - pivot.y) * (factor - 1.0);
    shape.move(dx, dy);
  }
}

void ovsyannikov::printShapes(std::ostream & out, const Shape * const * shapes, std::size_t count)
{
  const double half = 0.5;
  const rectangle_t first = shapes[0]->getFrameRect();
  double left = first.pos.x - first.width * half;
  double right = first.pos.x + first.width * half;
  double bottom = first.pos.y - first.height * half;
  double top = first.pos.y + first.height * half;
  double total_area = 0.0;
  for (std::size_t i = 0; i < count; ++i)
  {
    const double area = shapes[i]->getArea();
    const rectangle_t frame = shapes[i]->getFrameRect();
    out << "Area: " << area << '\n';
    out << "Frame: ";
    printFrame(out, frame);

    total_area += area;
    const double frame_left = frame.pos.x - frame.width * half;
    const double frame_right = frame.pos.x + frame.width * half;
    const double frame_bottom = frame.pos.y - frame.height * half;
    const double frame_top = frame.pos.y + frame.height * half;
    if (frame_left < left)
    {
      left = frame_left;
    }
    if (frame_right > right)
    {
      right = frame_right;
    }
    if (frame_bottom < bottom)
    {
      bottom = frame_bottom;
    }
    if (frame_top > top)
    {
      top = frame_top;
    }
  }

  const rectangle_t total_frame{right - left, top - bottom, {(left + right) * half, (bottom + top) * half}};
  out << "Total area: " << total_area << '\n';
  out << "Total frame: ";
  printFrame(out, total_frame);
}

void ovsyannikov::printFrame(std::ostream & out, const rectangle_t & frame)
{
  out << frame.pos.x << ' ' << frame.pos.y << ' ' << frame.width << ' ' << frame.height << '\n';
}
