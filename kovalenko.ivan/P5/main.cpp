#include <algorithm>
#include <cstddef>
#include <iostream>
#include <stdexcept>

#include "../common/base-types.hpp"
#include "../common/diamond.hpp"
#include "../common/rectangle.hpp"
#include "../common/shape.hpp"
#include "../common/square.hpp"

namespace kovalenko {
  const int input_error_code = 1;
  const int internal_error_code = 2;

  const std::size_t shapes_count = 3;
  const double half = 0.5;

  static void printFrameRect(const rectangle_t& frame)
  {
    std::cout << "frame: width = " << frame.width << ", height = " << frame.height;
    std::cout << ", center = (" << frame.pos.x << ", " << frame.pos.y << ")\n";
  }

  static rectangle_t getTotalFrameRect(const Shape* const* shapes, std::size_t count)
  {
    const rectangle_t first_frame = shapes[0]->getFrameRect();
    double left = first_frame.pos.x - (first_frame.width * half);
    double right = first_frame.pos.x + (first_frame.width * half);
    double bottom = first_frame.pos.y - (first_frame.height * half);
    double top = first_frame.pos.y + (first_frame.height * half);
    for (std::size_t i = 1; i < count; ++i) {
      const rectangle_t frame = shapes[i]->getFrameRect();
      left = std::min(left, frame.pos.x - (frame.width * half));
      right = std::max(right, frame.pos.x + (frame.width * half));
      bottom = std::min(bottom, frame.pos.y - (frame.height * half));
      top = std::max(top, frame.pos.y + (frame.height * half));
    }
    const double width = right - left;
    const double height = top - bottom;
    return {width, height, {left + (width * half), bottom + (height * half)}};
  }

  static void printShapes(const Shape* const* shapes, const char* const* names, std::size_t count)
  {
    double total_area = 0.0;
    for (std::size_t i = 0; i < count; ++i) {
      const double area = shapes[i]->getArea();
      total_area += area;
      std::cout << names[i] << ": area = " << area << "\n";
      std::cout << "  ";
      printFrameRect(shapes[i]->getFrameRect());
    }
    std::cout << "Total area: " << total_area << "\n";
    std::cout << "Total ";
    printFrameRect(getTotalFrameRect(shapes, count));
  }

  static void scaleShapes(Shape* const* shapes, std::size_t count, const point_t& scale_center, double factor)
  {
    for (std::size_t i = 0; i < count; ++i) {
      Shape* shape = shapes[i];
      const point_t old_center = shape->getFrameRect().pos;
      shape->scale(factor);
      shape->move(scale_center);
      shape->move((old_center.x - scale_center.x) * factor, (old_center.y - scale_center.y) * factor);
    }
  }
}

int main()
{
  kovalenko::Shape* shapes[kovalenko::shapes_count] = {nullptr, nullptr, nullptr};
  const char* names[kovalenko::shapes_count] = {"Rectangle", "Square", "Diamond"};
  int result = 0;

  try {
    const double rectangle_x = -3.0;
    const double rectangle_y = 2.0;
    const double rectangle_width = 4.0;
    const double rectangle_height = 2.0;

    const double square_x = 2.0;
    const double square_y = 2.0;
    const double square_side = 3.0;

    const double diamond_x = 0.0;
    const double diamond_y = -3.0;
    const double diamond_horizontal = 6.0;
    const double diamond_vertical = 4.0;

    shapes[0] = new kovalenko::Rectangle({rectangle_x, rectangle_y}, rectangle_width, rectangle_height);
    shapes[1] = new kovalenko::Square({square_x, square_y}, square_side);
    shapes[2] = new kovalenko::Diamond({diamond_x, diamond_y}, diamond_horizontal, diamond_vertical);

    std::cout << "Before scaling:\n";
    kovalenko::printShapes(shapes, names, kovalenko::shapes_count);

    kovalenko::point_t scale_center = {0.0, 0.0};
    double factor = 0.0;

    if (!(std::cin >> scale_center.x >> scale_center.y >> factor)) {
      std::cerr << "Error: invalid scaling parameters\n";
      result = kovalenko::input_error_code;
    } else {
      kovalenko::scaleShapes(shapes, kovalenko::shapes_count, scale_center, factor);

      std::cout << "After scaling:\n";
      kovalenko::printShapes(shapes, names, kovalenko::shapes_count);
    }
  } catch (const std::invalid_argument& error) {
    std::cerr << "Error: " << error.what() << "\n";
    result = kovalenko::input_error_code;
  } catch (const std::exception& error) {
    std::cerr << "Error: " << error.what() << "\n";
    result = kovalenko::internal_error_code;
  }
  for (std::size_t i = 0; i < kovalenko::shapes_count; ++i) {
    delete shapes[i];
  }
  return result;
}
