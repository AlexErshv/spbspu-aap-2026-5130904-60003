#include "complexquad.hpp"
#include "rectangle.hpp"
#include "square.hpp"
#include "shape.hpp"
#include "base-types.hpp"
#include <iostream>
#include <cstddef>
#include <exception>
#include <stdexcept>

namespace venediktov
{
  constexpr double two = 2.0;

  rectangle_t findSumRect(const Shape* const* arr, const size_t size)
  {
    if (size == 0)
    {
      throw std::invalid_argument("Size must be positive");
    }
    const rectangle_t first_fig = arr[0]->getFrameRect();
    double min_x = first_fig.pos.x - first_fig.width / two;
    double max_x = first_fig.pos.x + first_fig.width / two;
    double min_y = first_fig.pos.y - first_fig.height / two;
    double max_y = first_fig.pos.y + first_fig.height / two;

    for (size_t i = 1; i < size; i++)
    {
      const rectangle_t i_fig = arr[i]->getFrameRect();
      const double min_border_x = i_fig.pos.x - i_fig.width / two;
      const double max_border_x = i_fig.pos.x + i_fig.width / two;
      const double min_border_y = i_fig.pos.y - i_fig.height / two;
      const double max_border_y = i_fig.pos.y + i_fig.height / two;

      if (min_border_x < min_x)
      {
        min_x = min_border_x;
      }
      if (min_border_y < min_y)
      {
        min_y = min_border_y;
      }
      if (max_border_x > max_x)
      {
        max_x = max_border_x;
      }
      if (max_border_y > max_y)
      {
        max_y = max_border_y;
      }
    }
    const double width = max_x - min_x;
    const double height = max_y - min_y;
    const point_t pos = {max_x - width / two, max_y - height / two};

    return {width, height, pos};
  }
  void print(const Shape* const* arr, const size_t size)
  {
    if (size == 0)
    {
      throw std::invalid_argument("Size must be positive");
    }
    double s_sum = 0.0;

    for (size_t i = 0; i < size; i++)
    {
      const double s = arr[i]->getArea();
      s_sum += s;
      const rectangle_t frame = arr[i]->getFrameRect();
      std::cout << i + 1 << ". S: " << s << "\n";
      std::cout << "Frame: " << frame.width << " " << frame.height << " " << frame.pos.x << " " << frame.pos.y << "\n";
    }
    std::cout << "Sum S: " << s_sum << "\n";
    const rectangle_t sumrect = findSumRect(arr, size);
    std::cout << "Sum Rect: " << sumrect.width << " " << sumrect.height << " " << sumrect.pos.x << " " << sumrect.pos.y
              << "\n";
  }
  void isoScale(Shape& fig, const point_t& pos, double factor)
  {
    if (factor <= 0.0)
    {
      throw std::invalid_argument("Factor must be positive");
    }
    const point_t old_pos = fig.getFrameRect().pos;
    fig.move(pos);
    const point_t new_pos = fig.getFrameRect().pos;
    const point_t d_pos = {-1 * factor * (new_pos.x - old_pos.x), -1 * factor * (new_pos.y - old_pos.y)};
    fig.move(d_pos.x, d_pos.y);
    fig.scale(factor);
  }
}

int main()
{
  constexpr size_t sizearr = 3;
  constexpr size_t third = 2;

  constexpr double sq_x = 3.1;
  constexpr double sq_y = 2.0;
  constexpr double sq_side = 5.6;
  constexpr double rect_y = 1.2;
  constexpr double rect_width = 2.4;
  constexpr double rect_height = 4.0;
  constexpr double quad_high = 3.4;
  constexpr double quad_right = 4.1;

  int code = 0;
  venediktov::Shape* arr[sizearr]{};
  try
  {
    arr[0] = new venediktov::Square({sq_x, sq_y}, sq_side);
    arr[1] = new venediktov::Rectangle({0.0, rect_y}, rect_width, rect_height);
    arr[third] = new venediktov::ComplexQuad({1.0, quad_high}, {quad_right, 1.0}, {quad_right, quad_high}, {1.0, 1.0});
    venediktov::print(arr, sizearr);
    double x = 0.0;
    double y = 0.0;
    double factor = 0.0;
    std::cout << "Enter x, y and factor: \n";
    std::cin >> x;
    std::cin >> y;
    std::cin >> factor;
    if (std::cin.fail())
    {
      throw std::invalid_argument("Incorrect data");
    }
    const venediktov::point_t user_pos = {x, y};
    for (size_t i = 0; i < sizearr; i++)
    {
      venediktov::isoScale(*arr[i], user_pos, factor);
    }
    venediktov::print(arr, sizearr);
  }
  catch (const std::exception& e)
  {
    code = 1;
    std::cerr << "ERROR: " << e.what() << "\n";
  }

  for (size_t i = 0; i < sizearr; i++)
  {
    delete arr[i];
  }

  return code;
}
