#include <cstddef>
#include <iostream>
#include <stdexcept>

#include "composite-shape.hpp"
#include "../common/concave.hpp"
#include "../common/rectangle.hpp"
#include "../common/shape-utils.hpp"
#include "../common/shape.hpp"
#include "../common/xquare.hpp"

namespace sardanov
{
  namespace
  {
    void scaleAll(CompositeShape& shapes, const point_t& point, double factor)
    {
      for (std::size_t i = 0; i < shapes.size(); ++i)
      {
        scaleShape(shapes.get(i), point, factor);
      }
    }

    rectangle_t getOverallFrameRect(const CompositeShape& shapes)
    {
      rectangle_t overall = shapes.first().getFrameRect();
      for (std::size_t i = 1; i < shapes.size(); ++i)
      {
        overall = uniteFrameRects(overall, shapes.get(i).getFrameRect());
      }
      return overall;
    }

    void printShapes(const CompositeShape& shapes)
    {
      double total_area = 0.0;
      for (std::size_t i = 0; i < shapes.size(); ++i)
      {
        const double area = shapes.get(i).getArea();
        total_area += area;
        std::cout << "Shape " << (i + 1) << ":\n";
        std::cout << "Area: " << area << "\n";
        std::cout << "Frame rectangle: ";
        printFrameRect(shapes.get(i).getFrameRect());
        std::cout << "\n";
      }
      std::cout << "Total area: " << total_area << "\n";
      std::cout << "Overall frame rectangle: ";
      printFrameRect(getOverallFrameRect(shapes));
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
  const std::size_t concave_pos = 2;

  int ret_code = 0;

  try
  {
    sardanov::CompositeShape shapes;
    sardanov::Shape* const xquare = new sardanov::Xquare({xquare_x, xquare_y}, xquare_side);
    try
    {
      shapes.append(xquare);
    }
    catch (...)
    {
      delete xquare;
      throw;
    }
    sardanov::Shape* const rectangle = new sardanov::Rectangle({rect_x, rect_y}, rect_width, rect_height);
    try
    {
      shapes.preappend(rectangle);
    }
    catch (...)
    {
      delete rectangle;
      throw;
    }
    sardanov::Shape* const concave = new sardanov::Concave({a_x, a_y}, {b_x, b_y}, {c_x, c_y}, {center_x, center_y});
    try
    {
      shapes.add(concave_pos, concave);
    }
    catch (...)
    {
      delete concave;
      throw;
    }

    std::cout << "Before scaling:\n";
    sardanov::printShapes(shapes);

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
      sardanov::scaleAll(shapes, point, factor);

      std::cout << "After scaling:\n";
      sardanov::printShapes(shapes);
    }
  }
  catch (const std::exception& e)
  {
    std::cerr << "Error: " << e.what() << "\n";
    ret_code = 2;
  }

  return ret_code;
}
