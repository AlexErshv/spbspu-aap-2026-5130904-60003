#include <cstddef>
#include <iostream>
#include <utility>
#include <exception>
#include <stdexcept>

#include "base-types.hpp"
#include "shape.hpp"
#include "rectangle.hpp"
#include "bubble.hpp"
#include "polygon.hpp"

namespace boretskii
{
  constexpr int invalidInputCode = 1;

  constexpr double half = 2.0;

  constexpr double rectangleWidth = 10.0;
  constexpr double rectangleHeight = 5.0;

  constexpr double bubbleRadius = 3.0;
  constexpr double bubbleGeoCoordinate = 10.0;
  constexpr double bubbleRealCoordinate = 12.0;

  constexpr double polygonMinCoordinate = -5.0;
  constexpr double polygonMaxCoordinate = 5.0;

  static void printInfo(const Shape* const* shapes, std::size_t count)
  {
    double total_area = 0.0;

    const rectangle_t first_frame = shapes[0]->getFrameRect();
    double min_x = first_frame.pos.x - first_frame.width / half;
    double max_x = first_frame.pos.x + first_frame.width / half;
    double min_y = first_frame.pos.y - first_frame.height / half;
    double max_y = first_frame.pos.y + first_frame.height / half;

    for (std::size_t i = 0; i < count; ++i)
    {
      const double area = shapes[i]->getArea();
      const rectangle_t frame = shapes[i]->getFrameRect();

      total_area += area;

      std::cout << "Shape " << (i + 1) << " Area: " << area << "\n";
      std::cout << "Frame: " << frame.width << "x" << frame.height;
      std::cout << " at (" << frame.pos.x << ", " << frame.pos.y << ")\n";

      const double left = frame.pos.x - frame.width / half;
      const double right = frame.pos.x + frame.width / half;
      const double bottom = frame.pos.y - frame.height / half;
      const double top = frame.pos.y + frame.height / half;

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

    std::cout << "Total Area: " << total_area << "\n";
    std::cout << "Overall Frame: " << (max_x - min_x) << "x" << (max_y - min_y);
    std::cout << " at (" << (max_x + min_x) / half << ", " << (max_y + min_y) / half << ")\n\n";
  }

  static void scaleAll(Shape* const* shapes, const std::size_t count, const point_t& p, const double k)
  {
    for (std::size_t i = 0; i < count; ++i)
    {
      const point_t center = shapes[i]->getFrameRect().pos;

      const double dx = (1.0 - k) * (p.x - center.x);
      const double dy = (1.0 - k) * (p.y - center.y);

      shapes[i]->scale(k);
      shapes[i]->move(dx, dy);
    }
  }
}

int main()
{
  boretskii::Shape* shapes[] = {nullptr, nullptr, nullptr};

  boretskii::Polygon* source_poly = nullptr;
  boretskii::Polygon* copied_poly = nullptr;

  try
  {
    shapes[0] = new boretskii::Rectangle({0.0, 0.0}, boretskii::rectangleWidth, boretskii::rectangleHeight);

    shapes[1] = new boretskii::Bubble(boretskii::bubbleRadius,
        {boretskii::bubbleGeoCoordinate, boretskii::bubbleGeoCoordinate},
        {boretskii::bubbleRealCoordinate, boretskii::bubbleRealCoordinate});

    const boretskii::point_t poly_verts[] = {{boretskii::polygonMinCoordinate, boretskii::polygonMinCoordinate},
        {boretskii::polygonMaxCoordinate, boretskii::polygonMinCoordinate},
        {boretskii::polygonMaxCoordinate, boretskii::polygonMaxCoordinate},
        {boretskii::polygonMinCoordinate, boretskii::polygonMaxCoordinate}};

    const std::size_t poly_verts_count = sizeof(poly_verts) / sizeof(poly_verts[0]);

    source_poly = new boretskii::Polygon(poly_verts, poly_verts_count);
    copied_poly = new boretskii::Polygon(*source_poly);

    shapes[2] = new boretskii::Polygon(std::move(*copied_poly));

    delete copied_poly;
    copied_poly = nullptr;

    delete source_poly;
    source_poly = nullptr;

    const std::size_t count = sizeof(shapes) / sizeof(shapes[0]);

    std::cout << "Before scaling:\n";
    boretskii::printInfo(shapes, count);

    boretskii::point_t p = {0.0, 0.0};
    double k = 0.0;

    std::cout << "Enter scaling point (x y) and coefficient k: ";

    std::cin >> p.x >> p.y >> k;

    if (!std::cin || k <= 0.0)
    {
      throw std::invalid_argument("invalid scaling parameters");
    }

    boretskii::scaleAll(shapes, count, p, k);

    std::cout << "\nAfter scaling:\n";
    boretskii::printInfo(shapes, count);
  }
  catch (const std::exception& error)
  {
    std::cerr << "Error: " << error.what() << "\n";

    for (std::size_t i = 0; i < sizeof(shapes) / sizeof(shapes[0]); ++i)
    {
      delete shapes[i];
    }

    delete copied_poly;
    delete source_poly;

    return boretskii::invalidInputCode;
  }

  for (std::size_t i = 0; i < sizeof(shapes) / sizeof(shapes[0]); ++i)
  {
    delete shapes[i];
  }

  return 0;
}
