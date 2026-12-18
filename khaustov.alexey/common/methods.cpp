#include "methods.hpp"
#include "shape.hpp"

#include <iostream>
#include <stdexcept>

double khaustov::abs(double number)
{
  if (number < 0)
  {
    return -number;
  }
  else
  {
    return number;
  }
}

double khaustov::min(double number1, double number2)
{
  if (number1 < number2)
  {
    return number1;
  }
  else
  {
    return number2;
  }
}

double khaustov::max(double number1, double number2)
{
  if (number1 > number2)
  {
    return number1;
  }
  else
  {
    return number2;
  }
}

char khaustov::getSign(double number)
{
  if (number < 0)
  {
    return '-';
  }
  if (number > 0)
  {
    return '+';
  }

  return '0';
}

void khaustov::printFrameRect(const rectangle_t& frame_rect)
{
  std::cout << "Frame rectangle: width = " << frame_rect.width;
  std::cout << " height = " << frame_rect.height;
  std::cout << " center = (" << frame_rect.center.x << ", " << frame_rect.center.y << ")\n";
}

khaustov::rectangle_t khaustov::getCommonFrameRect(const rectangle_t* frame_rects, size_t count)
{
  if (count == 0)
  {
    throw std::invalid_argument("No figures");
  }

  double x_min = frame_rects[0].center.x - frame_rects[0].width / 2;
  double x_max = frame_rects[0].center.x + frame_rects[0].width / 2;

  double y_min = frame_rects[0].center.y - frame_rects[0].height / 2;
  double y_max = frame_rects[0].center.y + frame_rects[0].height / 2;

  for (size_t i = 1; i < count; i++)
  {
    x_min = khaustov::min(x_min, frame_rects[i].center.x - frame_rects[i].width / 2);
    x_max = khaustov::max(x_max, frame_rects[i].center.x + frame_rects[i].width / 2);

    y_min = khaustov::min(y_min, frame_rects[i].center.y - frame_rects[i].height / 2);
    y_max = khaustov::max(y_max, frame_rects[i].center.y + frame_rects[i].height / 2);
  }

  rectangle_t frame_rect{};
  frame_rect.width = x_max - x_min;
  frame_rect.height = y_max - y_min;
  frame_rect.center = {(x_min + x_max) / 2, (y_min + y_max) / 2};

  return frame_rect;
}

void khaustov::scaleShapes(Shape** figures, size_t count, const point_t& scale_point, double factor)
{
  if (factor <= 0)
  {
    throw std::invalid_argument("Incorrect factor");
  }

  for (size_t i = 0; i < count; i++)
  {
    if (figures[i] == nullptr)
    {
      throw std::invalid_argument("No figure");
    }

    const point_t old_center = figures[i]->getFrameRect().center;
    figures[i]->scale(factor);
    const point_t new_center = figures[i]->getFrameRect().center;

    const double dx = scale_point.x + (old_center.x - scale_point.x) * factor - new_center.x;
    const double dy = scale_point.y + (old_center.y - scale_point.y) * factor - new_center.y;

    figures[i]->move(dx, dy);
  }
}

void khaustov::printInfo(const Shape* const* figures, size_t count)
{
  if (count == 0)
  {
    throw std::invalid_argument("No figures");
  }

  rectangle_t* const frameRects = new rectangle_t[count];

  try
  {
    double sum_area = 0.0;

    for (size_t i = 0; i < count; i++)
    {
      if (figures[i] == nullptr)
      {
        throw std::invalid_argument("No figure");
      }

      const double area = figures[i]->getArea();

      std::cout << "Figure " << i + 1 << ":\n";
      std::cout << "Area: " << area << "\n";

      frameRects[i] = figures[i]->getFrameRect();
      sum_area += area;

      khaustov::printFrameRect(frameRects[i]);
    }

    std::cout << "Summary area: " << sum_area << "\n";
    std::cout << "Common ";
    const rectangle_t commonFrameRect = khaustov::getCommonFrameRect(frameRects, count);

    khaustov::printFrameRect(commonFrameRect);
    std::cout << "\n";
  }
  catch (...)
  {
    delete[] frameRects;
    throw;
  }

  delete[] frameRects;
}

void khaustov::deleteFigures(Shape** shapes, size_t count)
{
  for (size_t i = 0; i < count; i++)
  {
    delete shapes[i];
    shapes[i] = nullptr;
  }
}
