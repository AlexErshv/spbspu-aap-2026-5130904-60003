#include "ellipse.hpp"
#include "rectangle.hpp"
#include "triangle.hpp"

#include <array>
#include <cmath>
#include <cstddef>
#include <iomanip>
#include <iostream>
#include <stdexcept>

namespace manhica
{
  namespace
  {
    constexpr double TWO = 2.0;

    constexpr double RECTANGLE_ONE_WIDTH = 4.0;
    constexpr double RECTANGLE_ONE_HEIGHT = 2.0;

    constexpr double RECTANGLE_TWO_WIDTH = 3.0;
    constexpr double RECTANGLE_TWO_HEIGHT = 5.0;
    constexpr double RECTANGLE_TWO_X = 7.0;
    constexpr double RECTANGLE_TWO_Y = 2.0;

    constexpr double TRIANGLE_LEFT_X = -2.0;
    constexpr double TRIANGLE_RIGHT_X = 2.0;
    constexpr double TRIANGLE_TOP_Y = 4.0;

    constexpr double ELLIPSE_CENTER_X = 5.0;
    constexpr double ELLIPSE_CENTER_Y = 5.0;
    constexpr double ELLIPSE_RADIUS_X = 3.0;
    constexpr double ELLIPSE_RADIUS_Y = 2.0;
  }

  void scaleShapes(Shape *const *const shapes, std::size_t count, const point_t &point, double factor)
  {
    if (!std::isfinite(factor) || factor <= 0.0)
    {
      throw std::invalid_argument("Scale factor must be positive and finite");
    }

    if (count > 0 && shapes == nullptr)
    {
      throw std::invalid_argument("Shapes array must not be null");
    }

    for (std::size_t i = 0; i < count; ++i)
    {
      if (shapes[i] == nullptr)
      {
        throw std::invalid_argument("Shape pointer must not be null");
      }

      const point_t old_frame_center = shapes[i]->getFrameRect().pos;

      shapes[i]->move(point);

      const point_t moved_frame_center = shapes[i]->getFrameRect().pos;

      const double dx = factor * (old_frame_center.x - moved_frame_center.x);
      const double dy = factor * (old_frame_center.y - moved_frame_center.y);

      shapes[i]->scale(factor);
      shapes[i]->move(dx, dy);
    }
  }

  rectangle_t getOverallFrameRect(Shape *const *const shapes, std::size_t count)
  {
    if (count == 0)
    {
      throw std::invalid_argument("There must be at least one shape");
    }

    if (shapes == nullptr)
    {
      throw std::invalid_argument("Shapes array must not be null");
    }

    for (std::size_t i = 0; i < count; ++i)
    {
      if (shapes[i] == nullptr)
      {
        throw std::invalid_argument("Shape pointer must not be null");
      }
    }

    const rectangle_t first_frame = shapes[0]->getFrameRect();

    double min_x = first_frame.pos.x - first_frame.width / TWO;
    double max_x = first_frame.pos.x + first_frame.width / TWO;
    double min_y = first_frame.pos.y - first_frame.height / TWO;
    double max_y = first_frame.pos.y + first_frame.height / TWO;

    for (std::size_t i = 1; i < count; ++i)
    {
      const rectangle_t frame = shapes[i]->getFrameRect();

      const double left = frame.pos.x - frame.width / TWO;
      const double right = frame.pos.x + frame.width / TWO;
      const double bottom = frame.pos.y - frame.height / TWO;
      const double top = frame.pos.y + frame.height / TWO;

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

    return {max_x - min_x, max_y - min_y, {(min_x + max_x) / TWO, (min_y + max_y) / TWO}};
  }

  void printShapes(Shape *const *const shapes, std::size_t count)
  {
    double total_area = 0.0;

    for (std::size_t i = 0; i < count; ++i)
    {
      const rectangle_t frame = shapes[i]->getFrameRect();
      const double area = shapes[i]->getArea();

      total_area += area;

      std::cout << "Shape " << i + 1 << ":\n";
      std::cout << "  Area: " << area << '\n';
      std::cout << "  Frame rectangle:\n";
      std::cout << "    Width: " << frame.width << '\n';
      std::cout << "    Height: " << frame.height << '\n';
      std::cout << "    Center: (" << frame.pos.x << ", " << frame.pos.y << ")\n";
    }

    const rectangle_t overall = getOverallFrameRect(shapes, count);

    std::cout << "Total area: " << total_area << '\n';
    std::cout << "Overall frame rectangle:\n";
    std::cout << "  Width: " << overall.width << '\n';
    std::cout << "  Height: " << overall.height << '\n';
    std::cout << "  Center: (" << overall.pos.x << ", " << overall.pos.y << ")\n";
  }
}

int main()
{
  using namespace manhica;

  std::array< Shape *, 4 > shapes = {nullptr, nullptr, nullptr, nullptr};

  int result = 0;

  try
  {
    shapes[0] = new Rectangle(RECTANGLE_ONE_WIDTH, RECTANGLE_ONE_HEIGHT, {0.0, 0.0});

    shapes[1] = new Rectangle(RECTANGLE_TWO_WIDTH, RECTANGLE_TWO_HEIGHT, {RECTANGLE_TWO_X, RECTANGLE_TWO_Y});

    shapes[2] = new Triangle({TRIANGLE_LEFT_X, 0.0}, {0.0, TRIANGLE_TOP_Y}, {TRIANGLE_RIGHT_X, 0.0});

    shapes[3] = new Ellipse({ELLIPSE_CENTER_X, ELLIPSE_CENTER_Y}, ELLIPSE_RADIUS_X, ELLIPSE_RADIUS_Y);

    std::cout << std::fixed << std::setprecision(2);

    std::cout << "=== BEFORE SCALING ===\n";
    printShapes(shapes.data(), shapes.size());

    point_t scaling_point = {};
    double scaling_factor = 0.0;

    std::cout << "\nEnter scaling point coordinates (x y): ";

    if (!(std::cin >> scaling_point.x >> scaling_point.y) || !std::isfinite(scaling_point.x)
        || !std::isfinite(scaling_point.y))
    {
      std::cerr << "Error: invalid point coordinates\n";
      result = 1;
    }
    else
    {
      std::cout << "Enter scaling factor: ";

      if (!(std::cin >> scaling_factor) || !std::isfinite(scaling_factor) || scaling_factor <= 0.0)
      {
        std::cerr << "Error: scaling factor must be positive and finite\n";
        result = 1;
      }
      else
      {
        scaleShapes(shapes.data(), shapes.size(), scaling_point, scaling_factor);

        std::cout << "\n=== AFTER SCALING ===\n";
        printShapes(shapes.data(), shapes.size());
      }
    }
  }
  catch (const std::exception &error)
  {
    std::cerr << "Error: " << error.what() << '\n';
    result = 1;
  }

  for (const Shape *const shape : shapes)
  {
    delete shape;
  }
  return result;
}
