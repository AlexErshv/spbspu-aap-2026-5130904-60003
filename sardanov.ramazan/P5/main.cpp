#include <cstddef>
#include <iostream>
#include <stdexcept>

#include "../common/concave.hpp"
#include "../common/rectangle.hpp"
#include "../common/shape-utils.hpp"
#include "../common/shape.hpp"
#include "../common/xquare.hpp"

namespace sardanov
{
  namespace
  {
    void deleteShapes(Shape* const* shapes, std::size_t size)
    {
      for (std::size_t i = 0; i < size; ++i)
      {
        delete shapes[i];
      }
    }

    void scaleAll(Shape* const* shapes, std::size_t size, const point_t& point, double factor)
    {
      for (std::size_t i = 0; i < size; ++i)
      {
        scaleShape(*shapes[i], point, factor);
      }
    }

    rectangle_t getOverallFrameRect(const Shape* const* shapes, std::size_t size)
    {
      rectangle_t overall = shapes[0]->getFrameRect();
      for (std::size_t i = 1; i < size; ++i)
      {
        overall = uniteFrameRects(overall, shapes[i]->getFrameRect());
      }
      return overall;
    }

    void printShapes(const Shape* const* shapes, std::size_t size)
    {
      double total_area = 0.0;
      for (std::size_t i = 0; i < size; ++i)
      {
        const double area = shapes[i]->getArea();
        total_area += area;
        std::cout << "Shape " << (i + 1) << ":\n";
        std::cout << "Area: " << area << "\n";
        std::cout << "Frame rectangle: ";
        printFrameRect(shapes[i]->getFrameRect());
        std::cout << "\n";
      }
      std::cout << "Total area: " << total_area << "\n";
      std::cout << "Overall frame rectangle: ";
      printFrameRect(getOverallFrameRect(shapes, size));
    }
  }
}

int main()
{
  const double rect_x = -2.0;
  const double rect_y = 1.0;
  const double rect_width = 3.0;
  const double rect_height = 2.0;
  const double xquare_x = 4.0;
  const double xquare_y = 2.0;
  const double xquare_side = 2.0;
  const double a_x = 0.0;
  const double a_y = 0.0;
  const double b_x = 4.0;
  const double b_y = 0.0;
  const double c_x = 4.0;
  const double c_y = 4.0;
  const double center_x = 2.0;
  const double center_y = 1.0;

  const std::size_t size = 3;
  sardanov::Shape* shapes[size] = {nullptr, nullptr, nullptr};

  int ret_code = 0;

  try
  {
    shapes[0] = new sardanov::Rectangle({rect_x, rect_y}, rect_width, rect_height);
    shapes[1] = new sardanov::Xquare({xquare_x, xquare_y}, xquare_side);
    shapes[2] = new sardanov::Concave({a_x, a_y}, {b_x, b_y}, {c_x, c_y}, {center_x, center_y});

    std::cout << "Before scaling:\n";
    sardanov::printShapes(shapes, size);

    sardanov::point_t point = {0.0, 0.0};
    double factor = 0.0;

    std::cin >> point.x >> point.y >> factor;

    if (!std::cin || factor <= 0.0)
    {
      std::cerr << "Invalid input: expected x, y and positive scale factor\n";
      ret_code = 1;
    }
    else
    {
      sardanov::scaleAll(shapes, size, point, factor);

      std::cout << "After scaling:\n";
      sardanov::printShapes(shapes, size);
    }
  }
  catch (const std::exception& e)
  {
    std::cerr << "Error: " << e.what() << "\n";
    ret_code = 2;
  }

  sardanov::deleteShapes(shapes, size);

  return ret_code;
}
