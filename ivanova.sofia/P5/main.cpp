#include <algorithm>
#include <iostream>
#include <stdexcept>
#include "../common/base-types.hpp"
#include "../common/ellipse.hpp"
#include "../common/polygon.hpp"
#include "../common/rectangle.hpp"
#include "../common/shape.hpp"

namespace ivanova
{
  const double two = 2.0;

  const double rectWidth = 6.0;
  const double rectHeight = 4.0;
  const double rectX = 3.0;
  const double rectY = 2.0;

  const double ellipseX = 0.0;
  const double ellipseY = 0.0;
  const double ellipseR1 = 3.0;
  const double ellipseR2 = 2.0;

  const double polyX1 = 2.0;
  const double polyY1 = 2.0;
  const double polyX2 = 6.0;
  const double polyY2 = 2.0;
  const double polyX3 = 4.0;
  const double polyY3 = 6.0;

  void scaleAroundPoint(Shape* shape, point_t center, double factor)
  {
    if (shape == nullptr || factor <= 0.0)
    {
      throw std::invalid_argument("Invalid arguments for scaling");
    }

    const point_t old_pos = shape->getFrameRect().pos;
    shape->move(center);
    const point_t new_pos = shape->getFrameRect().pos;
    shape->scale(factor);

    const double dx = factor * (old_pos.x - new_pos.x);
    const double dy = factor * (old_pos.y - new_pos.y);
    shape->move(dx, dy);
  }

  double getTotalArea(Shape** shapes, int count)
  {
    double sum = 0.0;
    for (int i = 0; i < count; ++i)
    {
      sum += shapes[i]->getArea();
    }
    return sum;
  }

  rectangle_t getTotalFrameRect(Shape** shapes, int count)
  {
    const rectangle_t first = shapes[0]->getFrameRect();
    double min_x = first.pos.x - first.width / two;
    double max_x = first.pos.x + first.width / two;
    double min_y = first.pos.y - first.height / two;
    double max_y = first.pos.y + first.height / two;

    for (int i = 1; i < count; ++i)
    {
      const rectangle_t r = shapes[i]->getFrameRect();
      const double left = r.pos.x - r.width / two;
      const double right = r.pos.x + r.width / two;
      const double bottom = r.pos.y - r.height / two;
      const double top = r.pos.y + r.height / two;

      min_x = std::min(min_x, left);
      max_x = std::max(max_x, right);
      min_y = std::min(min_y, bottom);
      max_y = std::max(max_y, top);
    }

    rectangle_t result;
    result.width = max_x - min_x;
    result.height = max_y - min_y;
    result.pos.x = (min_x + max_x) / two;
    result.pos.y = (min_y + max_y) / two;
    return result;
  }

  void printShapes(Shape** shapes, int count)
  {
    for (int i = 0; i < count; ++i)
    {
      const rectangle_t r = shapes[i]->getFrameRect();
      std::cout << "Figure " << (i + 1) << ": area = " << shapes[i]->getArea();
      std::cout << ", frame = (" << r.width << ", " << r.height;
      std::cout << ", pos = (" << r.pos.x << ", " << r.pos.y << "))\n";
    }

    const rectangle_t total = getTotalFrameRect(shapes, count);
    std::cout << "Total area = " << getTotalArea(shapes, count) << '\n';
    std::cout << "Total frame = (" << total.width << ", " << total.height;
    std::cout << ", pos = (" << total.pos.x << ", " << total.pos.y << "))\n";
  }

  void freeShapes(Shape* shapes[], int count)
  {
    for (int i = 0; i < count; ++i)
    {
      delete shapes[i];
    }
  }
}

int main()
{
  using namespace ivanova;

  const int count = 3;
  Shape* shapes[count] = {nullptr, nullptr, nullptr};

  const point_t pts[] = {{polyX1, polyY1}, {polyX2, polyY2}, {polyX3, polyY3}};

  try
  {
    shapes[0] = new Rectangle(rectWidth, rectHeight, {rectX, rectY});
    shapes[1] = new Ellipse(ellipseR1, ellipseR2, {ellipseX, ellipseY});
    shapes[2] = new Polygon(pts, 3);
  }
  catch (const std::exception& e)
  {
    std::cerr << "Error: " << e.what() << '\n';
    freeShapes(shapes, count);
    return 1;
  }

  std::cout << "Before scaling:\n";
  printShapes(shapes, count);

  double point_x = 0.0;
  double point_y = 0.0;
  double factor = 0.0;

  std::cout << "Enter center X, Y and scale factor: ";
  if (!(std::cin >> point_x >> point_y >> factor))
  {
    std::cerr << "Error: wrong input\n";
    freeShapes(shapes, count);
    return 1;
  }

  if (factor <= 0.0)
  {
    std::cerr << "Error: factor must be over 0\n";
    freeShapes(shapes, count);
    return 1;
  }

  try
  {
    const point_t center = {point_x, point_y};
    for (int i = 0; i < count; ++i)
    {
      scaleAroundPoint(shapes[i], center, factor);
    }
  }
  catch (const std::exception& e)
  {
    std::cerr << "Error: " << e.what() << '\n';
    freeShapes(shapes, count);
    return 1;
  }

  std::cout << "\nAfter scaling:\n";
  printShapes(shapes, count);

  freeShapes(shapes, count);
  return 0;
}
