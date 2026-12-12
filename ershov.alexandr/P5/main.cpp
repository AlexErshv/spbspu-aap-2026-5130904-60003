#include <iostream>
#include <stdexcept>
#include "../common/shape.hpp"

namespace ershov
{
  constexpr double half_divisor = 2.0;

  void clearShapes(Shape** shapes, size_t count) noexcept
  {
    if (!shapes)
    {
      return;
    }
    for (size_t i = 0; i < count; ++i)
    {
      delete shapes[i];
    }
    delete[] shapes;
  }

  void scaleShapeAroundPoint(Shape* shape, const point_t& origin, double factor)
  {
    const point_t frame_before = shape->getFrameRect().pos;
    shape->move(origin);
    const point_t frame_at_origin = shape->getFrameRect().pos;

    const double dx = frame_before.x - frame_at_origin.x;
    const double dy = frame_before.y - frame_at_origin.y;

    shape->scale(factor);
    shape->move(dx * factor, dy * factor);
  }

  rectangle_t getTotalFrameRect(const Shape* const* shapes, size_t count)
  {
    const rectangle_t first = shapes[0]->getFrameRect();
    double min_x = first.pos.x - first.width / half_divisor;
    double max_x = first.pos.x + first.width / half_divisor;
    double min_y = first.pos.y - first.height / half_divisor;
    double max_y = first.pos.y + first.height / half_divisor;

    for (size_t i = 1; i < count; ++i)
    {
      const rectangle_t r = shapes[i]->getFrameRect();
      const double left = r.pos.x - r.width / half_divisor;
      const double right = r.pos.x + r.width / half_divisor;
      const double bottom = r.pos.y - r.height / half_divisor;
      const double top = r.pos.y + r.height / half_divisor;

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

    const point_t center = {(min_x + max_x) / half_divisor, (min_y + max_y) / half_divisor};
    return {max_x - min_x, max_y - min_y, center};
  }

  void printShapesInfo(const Shape* const* shapes, size_t count)
  {
    double total_area = 0.0;
    for (size_t i = 0; i < count; ++i)
    {
      const double area = shapes[i]->getArea();
      const rectangle_t frame = shapes[i]->getFrameRect();
      total_area += area;

      std::cout << "Shape #" << i + 1 << ": Area = " << area << ", FrameRect = [width: " << frame.width
                << ", height: " << frame.height << ", center: (" << frame.pos.x << ", " << frame.pos.y << ")]\n";
    }

    const rectangle_t total_frame = getTotalFrameRect(shapes, count);
    std::cout << "Total Area = " << total_area << "\n";
    std::cout << "Total FrameRect = [width: " << total_frame.width << ", height: " << total_frame.height
              << ", center: (" << total_frame.pos.x << ", " << total_frame.pos.y << ")]\n";
  }
}

int main()
{
  const size_t count = 3;
  ershov::Shape** shapes = nullptr;

  try
  {
    constexpr double rect_w = 4.0;
    constexpr double rect_h = 2.0;
    constexpr double rect_x = 1.0;
    constexpr double rect_y = 1.0;

    constexpr double ellipse_rx = 3.0;
    constexpr double ellipse_ry = 2.0;
    constexpr double ellipse_x = 0.0;
    constexpr double ellipse_y = -3.0;

    constexpr double bubble_r = 5.0;
    constexpr double bubble_gx = 2.0;
    constexpr double bubble_gy = 2.0;
    constexpr double bubble_fx = 3.0;
    constexpr double bubble_fy = 2.0;

    shapes = new ershov::Shape*[count]{};
    shapes[0] = new ershov::Rectangle({rect_w, rect_h, {rect_x, rect_y}});
    shapes[1] = new ershov::Ellipse(ellipse_rx, ellipse_ry, {ellipse_x, ellipse_y});
    shapes[2] = new ershov::Bubble(bubble_r, {bubble_gx, bubble_gy}, {bubble_fx, bubble_fy});

    std::cout << "Before scaling:\n";
    ershov::printShapesInfo(shapes, count);

    double scale_x = 0.0;
    double scale_y = 0.0;
    double factor = 0.0;

    std::cout << "\nEnter scaling center and scale factor: ";
    if (!(std::cin >> scale_x >> scale_y >> factor))
    {
      ershov::clearShapes(shapes, count);
      std::cerr << "Error: Invalid input format\n";
      return 1;
    }

    const ershov::point_t scale_center = {scale_x, scale_y};
    for (size_t i = 0; i < count; ++i)
    {
      ershov::scaleShapeAroundPoint(shapes[i], scale_center, factor);
    }

    std::cout << "\nAfter scaling:\n";
    ershov::printShapesInfo(shapes, count);
  }
  catch (const std::exception& e)
  {
    ershov::clearShapes(shapes, count);
    std::cerr << "Error: " << e.what() << "\n";
    return 1;
  }

  ershov::clearShapes(shapes, count);
  return 0;
}
