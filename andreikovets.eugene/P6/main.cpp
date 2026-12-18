#include <algorithm>
#include <cstddef>
#include <iostream>
#include <stdexcept>

#include "../common/polygon.hpp"
#include "../common/rectangle.hpp"
#include "../common/square.hpp"
#include "multishape.hpp"

namespace andreikovets
{
  void scaleAroundPoint(Shape& shape, const point_t& scale_point, double factor)
  {
    const point_t init_pos = shape.getFrameRect().pos;
    shape.move(scale_point);
    const point_t after_pos = shape.getFrameRect().pos;
    shape.scale(factor);
    shape.move((init_pos.x - after_pos.x) * factor, (init_pos.y - after_pos.y) * factor);
  }

  rectangle_t getSumFrameRect(const MultiShape& shapes)
  {
    if (shapes.empty())
    {
      throw std::invalid_argument("Invalid input for getSumFrameRect");
    }
    const double div_two = 2.0;
    const rectangle_t first = shapes.first().getFrameRect();
    double min_x = first.pos.x - first.width / div_two;
    double max_x = first.pos.x + first.width / div_two;
    double min_y = first.pos.y - first.height / div_two;
    double max_y = first.pos.y + first.height / div_two;

    for (size_t i = 1; i < shapes.size(); ++i)
    {
      const rectangle_t rect = shapes.at(i).getFrameRect();
      min_x = std::min(min_x, rect.pos.x - rect.width / div_two);
      max_x = std::max(max_x, rect.pos.x + rect.width / div_two);
      min_y = std::min(min_y, rect.pos.y - rect.height / div_two);
      max_y = std::max(max_y, rect.pos.y + rect.height / div_two);
    }

    const point_t pos{(min_x + max_x) / div_two, (min_y + max_y) / div_two};
    return {max_x - min_x, max_y - min_y, pos};
  }

  void printShapesInfo(const MultiShape& shapes)
  {
    double sum_area = 0.0;
    for (size_t i = 0; i < shapes.size(); ++i)
    {
      const Shape& shape = shapes.at(i);
      const double area = shape.getArea();
      const rectangle_t rect = shape.getFrameRect();
      sum_area += area;

      std::cout << "Shape " << i + 1 << ":\n";
      std::cout << " -area: " << area << "\n";
      std::cout << "Frame rect " << i + 1 << ":\n";
      std::cout << " -width: " << rect.width << "\n";
      std::cout << " -height: " << rect.height << "\n";
      std::cout << " -pos: (" << rect.pos.x << ", " << rect.pos.y << ")\n";
    }

    const rectangle_t sum_rect = getSumFrameRect(shapes);
    std::cout << "Sum area: " << sum_area << "\n";
    std::cout << "Sum frame rect:\n";
    std::cout << " -width: " << sum_rect.width << "\n";
    std::cout << " -height: " << sum_rect.height << "\n";
    std::cout << " -pos: (" << sum_rect.pos.x << ", " << sum_rect.pos.y << ")\n";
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

  try
  {
    andreikovets::MultiShape shapes;

    const double square_size = 3.0;
    const andreikovets::point_t square_pos{-2.0, 2.0};
    shapes.append(new andreikovets::Square(square_size, square_pos));

    const double rect_w = 4.0;
    const double rect_h = 2.0;
    const andreikovets::point_t rect_pos{1.0, 1.0};
    shapes.preappend(new andreikovets::Rectangle(rect_w, rect_h, rect_pos));

    const andreikovets::point_t vertices[] = {{0.0, 0.0}, {4.0, 0.0}, {2.0, 3.0}};
    const size_t vertices_count = 3;
    shapes.add(new andreikovets::Polygon(vertices, vertices_count), 2);

    std::cout << "Before scaling:\n";
    andreikovets::printShapesInfo(shapes);

    andreikovets::MultiShape copy(shapes);
    for (size_t i = 0; i < copy.size(); ++i)
    {
      andreikovets::scaleAroundPoint(copy.at(i), scale_point, factor);
    }

    std::cout << "After scaling (copy):\n";
    andreikovets::printShapesInfo(copy);

    copy.dropFirst();
    copy.dropLast();
    std::cout << "After dropping first/last:\n";
    andreikovets::printShapesInfo(copy);

    return 0;
  }
  catch (const std::exception& e)
  {
    std::cerr << "Error: " << e.what() << "\n";
    return 1;
  }
}
