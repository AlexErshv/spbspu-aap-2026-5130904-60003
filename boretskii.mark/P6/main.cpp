#include <iostream>
#include <exception>
#include <stdexcept>
#include "../common/rectangle.hpp"
#include "../common/bubble.hpp"
#include "../common/polygon.hpp"
#include "composite-shape.hpp"

namespace boretskii
{
  void printInfo(const Shape& shape)
  {
    const rectangle_t frame = shape.getFrameRect();
    std::cout << "Area: " << shape.getArea() << "\n";
    std::cout << "Frame: " << frame.width << "x" << frame.height << "\n";
    std::cout << "Center: (" << frame.pos.x << ", " << frame.pos.y << ")\n";
  }
}

int main()
{
  int result = 0;

  try
  {
    boretskii::point_t point_from_user{};

    std::cout << "Enter X of scale point: ";
    std::cin >> point_from_user.x;
    if (std::cin.fail())
    {
      throw std::invalid_argument("Incorrect data");
    }

    std::cout << "Enter Y of scale point: ";
    std::cin >> point_from_user.y;
    if (std::cin.fail())
    {
      throw std::invalid_argument("Incorrect data");
    }

    std::cout << "Enter factor: ";
    double factor = 0.0;
    std::cin >> factor;
    if (std::cin.fail() || factor <= 0.0)
    {
      throw std::invalid_argument("Incorrect data");
    }

    const double rect_w = 10.0;
    const double rect_h = 5.0;
    const double bubble_r = 3.0;
    const double bubble_x = 10.0;
    const double bubble_y = 10.0;
    const double bubble_cx = 12.0;
    const double bubble_cy = 12.0;
    const double poly_x1 = -5.0;
    const double poly_y1 = -5.0;
    const double poly_x2 = 5.0;
    const double poly_y2 = -5.0;
    const double poly_x3 = 0.0;
    const double poly_y3 = 5.0;

    boretskii::CompositeShape comp;

    boretskii::Shape* const rect = new boretskii::Rectangle({0.0, 0.0}, rect_w, rect_h);
    try
    {
      comp.append(rect);
    }
    catch (...)
    {
      delete rect;
      throw;
    }

    const boretskii::point_t b_pos = {bubble_x, bubble_y};
    const boretskii::point_t b_real = {bubble_cx, bubble_cy};
    boretskii::Shape* const bubble = new boretskii::Bubble(bubble_r, b_pos, b_real);
    try
    {
      comp.append(bubble);
    }
    catch (...)
    {
      delete bubble;
      throw;
    }

    const boretskii::point_t p1 = {poly_x1, poly_y1};
    const boretskii::point_t p2 = {poly_x2, poly_y2};
    const boretskii::point_t p3 = {poly_x3, poly_y3};
    boretskii::point_t pts[] = {p1, p2, p3};
    boretskii::Shape* const poly = new boretskii::Polygon(pts, 3);
    try
    {
      comp.add(poly, 1);
    }
    catch (...)
    {
      delete poly;
      throw;
    }

    std::cout << "\nBefore scaling:\n";
    std::cout << "Size: " << comp.size() << "\n";
    boretskii::printInfo(comp);

    comp.scale(factor);
    comp.move(point_from_user);

    std::cout << "\nAfter scaling:\n";
    boretskii::printInfo(comp);

    const boretskii::CompositeShape copy = comp;
    std::cout << "\nCopy size: " << copy.size() << "\n";

    comp.dropFirst();
    std::cout << "Size after dropFirst: " << comp.size() << "\n";
  }
  catch (const std::invalid_argument& e)
  {
    std::cerr << "Error: " << e.what() << "\n";
    result = 1;
  }
  catch (const std::exception& e)
  {
    std::cerr << "Error: " << e.what() << "\n";
    result = 2;
  }

  return result;
}
