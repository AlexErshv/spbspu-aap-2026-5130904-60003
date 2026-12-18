#include <algorithm>
#include <cstddef>
#include <iostream>
#include <stdexcept>

#include "polygon.hpp"
#include "rectangle.hpp"
#include "square.hpp"

namespace andreikovets
{
  void scaleAroundPoint(Shape* shape, const point_t& scale_point, double factor)
  {
    const point_t initPos = shape->getFrameRect().pos;
    shape->move(scale_point);
    const point_t afterPos = shape->getFrameRect().pos;
    shape->scale(factor);
    shape->move((initPos.x - afterPos.x) * factor, (initPos.y - afterPos.y) * factor);
  }

  rectangle_t getSumFrameRect(const Shape* const* shapes, size_t count)
  {
    if ((shapes == nullptr) || (count == 0))
    {
      throw std::invalid_argument("Invalid input for getSumFrameRect");
    }
    const double div_two = 2.0;
    const rectangle_t first = shapes[0]->getFrameRect();
    double min_x = first.pos.x - first.width / div_two;
    double max_x = first.pos.x + first.width / div_two;
    double min_y = first.pos.y - first.height / div_two;
    double max_y = first.pos.y + first.height / div_two;

    for (size_t i = 1; i < count; ++i)
    {
      const rectangle_t rect = shapes[i]->getFrameRect();
      min_x = std::min(min_x, rect.pos.x - rect.width / div_two);
      max_x = std::max(max_x, rect.pos.x + rect.width / div_two);
      min_y = std::min(min_y, rect.pos.y - rect.height / div_two);
      max_y = std::max(max_y, rect.pos.y + rect.height / div_two);
    }

    const point_t pos{(min_x + max_x) / div_two, (min_y + max_y) / div_two};
    return {max_x - min_x, max_y - min_y, pos};
  }

  void printShapesInfo(const Shape* const* shapes, size_t count)
  {
    double sum_area = 0.0;
    for (size_t i = 0; i < count; ++i)
    {
      const double area = shapes[i]->getArea();
      const rectangle_t rect = shapes[i]->getFrameRect();
      sum_area += area;

      std::cout << "Shape " << i + 1 << ":\n";
      std::cout << " -area: " << area << "\n";
      std::cout << "Frame rect " << i + 1 << ":\n";
      std::cout << " -width: " << rect.width << "\n";
      std::cout << " -height: " << rect.height << "\n";
      std::cout << " -pos: (" << rect.pos.x << ", " << rect.pos.y << ")\n";
    }

    const rectangle_t sum_rect = getSumFrameRect(shapes, count);
    std::cout << "Sum area: " << sum_area << "\n";
    std::cout << "Sum frame rect:\n";
    std::cout << " -width: " << sum_rect.width << "\n";
    std::cout << " -height: " << sum_rect.height << "\n";
    std::cout << " -pos: (" << sum_rect.pos.x << ", " << sum_rect.pos.y << ")\n";
  }

  void clearShapes(Shape** shapes, size_t count)
  {
    if (shapes == nullptr)
    {
      return;
    }
    for (size_t i = 0; i < count; ++i)
    {
      delete shapes[i];
      shapes[i] = nullptr;
    }
  }
}

int main()
{
  andreikovets::point_t scale_point{0.0, 0.0};
  double factor = 0.0;
  std::cout << "Enter scale point (x y) and factor: ";
  if (!(std::cin >> scale_point.x >> scale_point.y >> factor))
  {
    std::cerr << "Error: invalid input\n";
    return 1;
  }
  const size_t count = 3;
  andreikovets::Shape* shapes[count] = {nullptr, nullptr, nullptr};

  try
  {
    const double rect_w = 4.0;
    const double rect_h = 2.0;
    const andreikovets::point_t rect_pos{1.0, 1.0};
    shapes[0] = new andreikovets::Rectangle(rect_w, rect_h, rect_pos);

    const double square_size = 3.0;
    const andreikovets::point_t square_pos{-2.0, 2.0};
    shapes[1] = new andreikovets::Square(square_size, square_pos);

    const andreikovets::point_t vertices[] = {{0.0, 0.0}, {4.0, 0.0}, {2.0, 3.0}};
    const size_t vertices_count = 3;
    shapes[2] = new andreikovets::Polygon(vertices, vertices_count);

    std::cout << "Before scaling:\n";
    andreikovets::printShapesInfo(shapes, count);

    for (size_t i = 0; i < count; ++i)
    {
      andreikovets::scaleAroundPoint(shapes[i], scale_point, factor);
    }

    std::cout << "After scaling:\n";
    andreikovets::printShapesInfo(shapes, count);

    andreikovets::clearShapes(shapes, count);
    return 0;
  }
  catch (const std::exception& e)
  {
    std::cerr << "Error: " << e.what() << "\n";
    andreikovets::clearShapes(shapes, count);
    return 1;
  }
}
