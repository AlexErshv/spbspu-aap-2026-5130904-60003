#include <algorithm>
#include <cstddef>
#include <iostream>
#include <stdexcept>

#include "../common/base-types.hpp"
#include "../common/diamond.hpp"
#include "../common/rectangle.hpp"
#include "../common/shape.hpp"
#include "../common/square.hpp"
#include "composite-shape.hpp"

namespace kovalenko {
  const int input_error_code = 1;
  const int internal_error_code = 2;

  const double half = 0.5;

  static void printFrameRect(const rectangle_t& frame)
  {
    std::cout << "frame: width = " << frame.width << ", height = " << frame.height;
    std::cout << ", center = (" << frame.pos.x << ", " << frame.pos.y << ")\n";
  }

  static rectangle_t getTotalFrameRect(const CompositeShape& shapes)
  {
    if (shapes.empty()) {
      return {0.0, 0.0, {0.0, 0.0}};
    }
    const rectangle_t first_frame = shapes.first().getFrameRect();
    double left = first_frame.pos.x - (first_frame.width * half);
    double right = first_frame.pos.x + (first_frame.width * half);
    double bottom = first_frame.pos.y - (first_frame.height * half);
    double top = first_frame.pos.y + (first_frame.height * half);
    for (std::size_t i = 1; i < shapes.size(); ++i) {
      const rectangle_t frame = shapes.get(i).getFrameRect();
      left = std::min(left, frame.pos.x - (frame.width * half));
      right = std::max(right, frame.pos.x + (frame.width * half));
      bottom = std::min(bottom, frame.pos.y - (frame.height * half));
      top = std::max(top, frame.pos.y + (frame.height * half));
    }
    const double width = right - left;
    const double height = top - bottom;
    return {width, height, {left + (width * half), bottom + (height * half)}};
  }

  static void printShapes(const CompositeShape& shapes)
  {
    if (shapes.empty()) {
      std::cout << "Composite shape is empty!!";
      return;
    }
    double total_area = 0.0;
    for (std::size_t i = 0; i < shapes.size(); ++i) {
      const Shape& shape = shapes.get(i);
      const double area = shape.getArea();
      total_area += area;
      std::cout << "Shape " << (i + 1) << ": area = " << area << "\n";
      std::cout << "  ";
      printFrameRect(shape.getFrameRect());
    }
    std::cout << "Total area: " << total_area << "\n";
    std::cout << "Total ";
    printFrameRect(getTotalFrameRect(shapes));
  }

  static void scaleShapes(CompositeShape& shapes, const point_t& scale_center, double factor)
  {
    for (std::size_t i = 0; i < shapes.size(); ++i) {
      Shape& shape = shapes.get(i);
      const point_t old_center = shape.getFrameRect().pos;
      shape.scale(factor);
      shape.move(scale_center);
      shape.move((old_center.x - scale_center.x) * factor, (old_center.y - scale_center.y) * factor);
    }
  }
}

int main()
{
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
    const std::size_t diamond_position = 1;

    kovalenko::CompositeShape shapes;
    kovalenko::Shape* const rect =
      new kovalenko::Rectangle({rectangle_x, rectangle_y}, rectangle_width, rectangle_height);
    try {
      shapes.append(rect);
    }
    catch (...) {
      delete rect;
      throw;
    }
    kovalenko::Shape* const square = new kovalenko::Square({square_x, square_y}, square_side);
    try {
      shapes.preappend(square);
    }
    catch (...) {
      delete square;
      throw;
    }
    kovalenko::Shape* const diamond =
      new kovalenko::Diamond({diamond_x, diamond_y}, diamond_horizontal, diamond_vertical);
    try {
      shapes.add(diamond_position, diamond);
    }
    catch (...) {
      delete diamond;
      throw;
    }
    std::cout << "Before scaling:\n";
    kovalenko::printShapes(shapes);

    kovalenko::point_t scale_center = {0.0, 0.0};
    double factor = 0.0;
    if (!(std::cin >> scale_center.x >> scale_center.y >> factor)) {
      std::cerr << "Error: invalid scaling parameters\n";
      result = kovalenko::input_error_code;
    } else {
      kovalenko::scaleShapes(shapes, scale_center, factor);

      std::cout << "After scaling:\n";
      kovalenko::printShapes(shapes);
    }
  } catch (const std::invalid_argument& error) {
    std::cerr << "Error: " << error.what() << "\n";
    result = kovalenko::input_error_code;
  } catch (const std::exception& error) {
    std::cerr << "Error: " << error.what() << "\n";
    result = kovalenko::internal_error_code;
  }
  return result;
}
