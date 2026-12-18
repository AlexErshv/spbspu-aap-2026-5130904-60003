#include <cstddef>
#include <iostream>
#include <stdexcept>
#include "base-types.hpp"
#include "bubble.hpp"
#include "rectangle.hpp"
#include "shape.hpp"
#include "xquare.hpp"

namespace erarslan {
  const std::size_t SHAPES_COUNT = 3;
  const double RECTANGLE_WIDTH = 4.0;
  const double RECTANGLE_HEIGHT = 2.0;
  const double XQUARE_X = 5.0;
  const double XQUARE_Y = -1.0;
  const double XQUARE_SIDE = 2.0;
  const double BUBBLE_X = -3.0;
  const double BUBBLE_Y = 4.0;
  const double BUBBLE_RADIUS = 2.0;
  const double BUBBLE_ANCHOR_X = -2.0;
  const double BUBBLE_ANCHOR_Y = 4.5;

  void printFrame(const rectangle_t& frame)
  {
    std::cout << "width " << frame.width << ", height " << frame.height;
    std::cout << ", center (" << frame.pos.x << ", " << frame.pos.y << ")\n";
  }

  void printShapes(const Shape* const* shapes, std::size_t count)
  {
    double total_area = 0.0;
    const rectangle_t first_frame = shapes[0]->getFrameRect();
    double left = first_frame.pos.x - first_frame.width / 2;
    double right = first_frame.pos.x + first_frame.width / 2;
    double bottom = first_frame.pos.y - first_frame.height / 2;
    double top = first_frame.pos.y + first_frame.height / 2;

    for (std::size_t i = 0; i < count; ++i) {
      const double area = shapes[i]->getArea();
      const rectangle_t frame = shapes[i]->getFrameRect();
      total_area += area;
      std::cout << "Shape " << i + 1 << ": area " << area << "; frame: ";
      printFrame(frame);

      const double frame_left = frame.pos.x - frame.width / 2;
      const double frame_right = frame.pos.x + frame.width / 2;
      const double frame_bottom = frame.pos.y - frame.height / 2;
      const double frame_top = frame.pos.y + frame.height / 2;
      left = frame_left < left ? frame_left : left;
      right = frame_right > right ? frame_right : right;
      bottom = frame_bottom < bottom ? frame_bottom : bottom;
      top = frame_top > top ? frame_top : top;
    }

    std::cout << "Total area: " << total_area << "\n";
    std::cout << "Total frame: ";
    const point_t total_center{(left + right) / 2, (bottom + top) / 2};
    printFrame(rectangle_t{right - left, top - bottom, total_center});
  }

  void scaleShape(Shape& shape, const point_t& point, double coefficient)
  {
    const point_t before = shape.getFrameRect().pos;
    shape.move(point);
    const point_t after = shape.getFrameRect().pos;
    const double dx = after.x - before.x;
    const double dy = after.y - before.y;
    shape.scale(coefficient);
    shape.move(-dx * coefficient, -dy * coefficient);
  }

  void scaleShapes(Shape* const* shapes, std::size_t count, const point_t& point, double coefficient)
  {
    for (std::size_t i = 0; i < count; ++i) {
      scaleShape(*shapes[i], point, coefficient);
    }
  }

  void deleteShapes(Shape* const* shapes, std::size_t count)
  {
    for (std::size_t i = 0; i < count; ++i) {
      delete shapes[i];
    }
  }
}

int main()
{
  using namespace erarslan;
  Shape* shapes[SHAPES_COUNT] = {nullptr, nullptr, nullptr};
  try {
    shapes[0] = new Rectangle(point_t{0.0, 0.0}, RECTANGLE_WIDTH, RECTANGLE_HEIGHT);
    shapes[1] = new Xquare(point_t{XQUARE_X, XQUARE_Y}, XQUARE_SIDE);
    shapes[2] = new Bubble(point_t{BUBBLE_X, BUBBLE_Y}, BUBBLE_RADIUS, point_t{BUBBLE_ANCHOR_X, BUBBLE_ANCHOR_Y});
  } catch (const std::exception& error) {
    deleteShapes(shapes, SHAPES_COUNT);
    std::cerr << "Error: " << error.what() << "\n";
    return 1;
  }

  std::cout << "Before scaling:\n";
  printShapes(shapes, SHAPES_COUNT);

  point_t point{0.0, 0.0};
  double coefficient = 0.0;
  if (!(std::cin >> point.x >> point.y >> coefficient) || coefficient <= 0.0) {
    deleteShapes(shapes, SHAPES_COUNT);
    std::cerr << "Error: invalid scaling parameters\n";
    return 1;
  }

  scaleShapes(shapes, SHAPES_COUNT, point, coefficient);
  std::cout << "After scaling:\n";
  printShapes(shapes, SHAPES_COUNT);
  deleteShapes(shapes, SHAPES_COUNT);
  return 0;
}
