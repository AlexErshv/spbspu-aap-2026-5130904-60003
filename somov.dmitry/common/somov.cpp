#include "somov.hpp"
#include "shape.hpp"
#include <iostream>
#include <stdexcept>

double somov::findMin(double x1, double x2, double x3)
{
  double result = x1;
  if (x2 < result)
  {
    result = x2;
  }
  if (x3 < result)
  {
    result = x3;
  }
  return result;
}

double somov::findMax(double x1, double x2, double x3)
{
  double result = x1;
  if (x2 > result)
  {
    result = x2;
  }
  if (x3 > result)
  {
    result = x3;
  }
  return result;
}

void somov::printRectangle(const rectangle_t& rect)
{
  std::cout << rect.width << " ";
  std::cout << rect.height << " ";
  std::cout << rect.pos.x << " ";
  std::cout << rect.pos.y << "\n";
}

void somov::scaleByDot(Shape& shape, const point_t& dot, double factor)
{
  const point_t oldPos = shape.getFrameRect().pos;
  shape.scale(factor);
  shape.move(dot);

  const double dx = factor * (oldPos.x - dot.x);
  const double dy = factor * (oldPos.y - dot.y);
  shape.move(dx, dy);
}

somov::rectangle_t somov::getBigFrameRect(const Shape* const* shapes, std::size_t count)
{
  if (count == 0)
  {
    throw std::invalid_argument("ERROR: No shapes!");
  }

  const double half = 0.5;
  const rectangle_t first = shapes[0]->getFrameRect();
  double min_x = first.pos.x - (first.width * half);
  double max_x = first.pos.x + (first.width * half);
  double min_y = first.pos.y - (first.height * half);
  double max_y = first.pos.y + (first.height * half);

  for (std::size_t i = 1; i < count; ++i)
  {
    const rectangle_t frame = shapes[i]->getFrameRect();
    const double x_min = frame.pos.x - (frame.width * half);
    const double x_max = frame.pos.x + (frame.width * half);
    const double y_min = frame.pos.y - (frame.height * half);
    const double y_max = frame.pos.y + (frame.height * half);
    if (x_min < min_x)
    {
      min_x = x_min;
    }
    if (x_max > max_x)
    {
      max_x = x_max;
    }
    if (y_min < min_y)
    {
      min_y = y_min;
    }
    if (y_max > max_y)
    {
      max_y = y_max;
    }
  }

  const double width = max_x - min_x;
  const double height = max_y - min_y;
  return {width, height, {min_x + (width * half), min_y + (height * half)}};
}
