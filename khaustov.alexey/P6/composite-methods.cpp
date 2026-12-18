#include <iostream>
#include <stdexcept>

#include "composite-methods.hpp"
#include "../common/methods.hpp"
#include "../common/shape.hpp"

namespace khaustov
{
  void scaleShapes(CompositeShape& figures, const point_t& scale_point, double factor)
  {
    if (factor <= 0)
    {
      throw std::invalid_argument("Incorrect factor");
    }

    for (size_t i = 0; i < figures.size(); ++i)
    {
      Shape& figure = figures.at(i);

      const point_t old_center = figure.getFrameRect().center;
      figure.scale(factor);
      const point_t new_center = figure.getFrameRect().center;

      const double dx = scale_point.x + (old_center.x - scale_point.x) * factor - new_center.x;
      const double dy = scale_point.y + (old_center.y - scale_point.y) * factor - new_center.y;

      figure.move(dx, dy);
    }
  }

  void printInfo(const CompositeShape& figures)
  {
    if (figures.size() == 0)
    {
      throw std::invalid_argument("No figures");
    }

    rectangle_t* const frameRects = new rectangle_t[figures.size()];

    try
    {
      double sum_area = 0.0;

      for (size_t i = 0; i < figures.size(); ++i)
      {
        const double area = figures.at(i).getArea();

        std::cout << "Figure " << i + 1 << ":\n";
        std::cout << "Area: " << area << "\n";

        frameRects[i] = figures.at(i).getFrameRect();
        sum_area += area;

        printFrameRect(frameRects[i]);
      }

      std::cout << "Summary area: " << sum_area << "\n";
      std::cout << "Common ";
      printFrameRect(getCommonFrameRect(frameRects, figures.size()));
      std::cout << "\n";
    }
    catch (...)
    {
      delete[] frameRects;
      throw;
    }

    delete[] frameRects;
  }
}
