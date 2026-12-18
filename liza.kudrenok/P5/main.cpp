#include <iostream>
#include <stdexcept>
#include "../common/rectangle.hpp"
#include "../common/xquare.hpp"
#include "../common/bubble.hpp"

namespace kudrenok
{
  const int success_code = 0;
  const int error_code = 1;
  const double half = 0.5;

  void scaleShape(Shape* shape, const point_t& pos, double k)
  {
    if (k <= 0.0)
    {
      throw std::invalid_argument("Invalid scale");
    }

    const rectangle_t r1 = shape->getFrameRect();
    shape->move(pos);
    const rectangle_t r2 = shape->getFrameRect();

    const double dx = (r1.pos.x - r2.pos.x) * k;
    const double dy = (r1.pos.y - r2.pos.y) * k;

    shape->scale(k);
    shape->move(dx, dy);
  }

  rectangle_t getTotalFrame(const Shape* const* shapes, size_t n)
  {
    if (n == 0)
    {
      return {0.0, 0.0, {0.0, 0.0}};
    }

    const rectangle_t first = shapes[0]->getFrameRect();
    double min_x = first.pos.x - first.width * half;
    double max_x = first.pos.x + first.width * half;
    double min_y = first.pos.y - first.height * half;
    double max_y = first.pos.y + first.height * half;

    for (size_t i = 1; i < n; ++i)
    {
      const rectangle_t box = shapes[i]->getFrameRect();
      const double left = box.pos.x - box.width * half;
      const double right = box.pos.x + box.width * half;
      const double bottom = box.pos.y - box.height * half;
      const double top = box.pos.y + box.height * half;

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

    const double w = max_x - min_x;
    const double h = max_y - min_y;
    return {w, h, {min_x + w * half, min_y + h * half}};
  }

  void printShapes(const Shape* const* shapes, size_t n)
  {
    double sum = 0.0;
    for (size_t i = 0; i < n; ++i)
    {
      const double area = shapes[i]->getArea();
      const rectangle_t box = shapes[i]->getFrameRect();
      sum += area;

      std::cout << "Shape " << i + 1 << ": area = " << area << "\n";
      std::cout << "Frame: w = " << box.width << ", h = " << box.height;
      std::cout << ", pos = (" << box.pos.x << ", " << box.pos.y << ")\n";
    }

    const rectangle_t res = getTotalFrame(shapes, n);
    std::cout << "Total area = " << sum << "\n";
    std::cout << "Total frame: w = " << res.width << ", h = " << res.height;
    std::cout << ", pos = (" << res.pos.x << ", " << res.pos.y << ")\n";
  }

  void deleteShapes(Shape** shapes, size_t n)
  {
    for (size_t i = 0; i < n; ++i)
    {
      delete shapes[i];
    }
  }
}

int main()
{
  const size_t n = 3;
  kudrenok::Shape* shapes[n] = {nullptr, nullptr, nullptr};

  const double rect_w = 4.0;
  const double rect_h = 2.0;
  const kudrenok::point_t rect_pos = {1.0, 1.0};

  const double xq_side = 2.0;
  const kudrenok::point_t xq_pos = {-2.0, 3.0};

  const kudrenok::point_t bub_cpos = {0.0, 0.0};
  const double bub_rad = 5.0;
  const kudrenok::point_t bub_pos = {1.0, 2.0};

  try
  {
    shapes[0] = new kudrenok::Rectangle(rect_w, rect_h, rect_pos);
    shapes[1] = new kudrenok::Xquare(xq_side, xq_pos);
    shapes[2] = new kudrenok::Bubble(bub_cpos, bub_rad, bub_pos);

    kudrenok::printShapes(shapes, n);

    kudrenok::point_t pos{0.0, 0.0};
    double k = 1.0;
    if (!(std::cin >> pos.x >> pos.y >> k) || k <= 0.0)
    {
      std::cerr << "Error: invalid input\n";
      kudrenok::deleteShapes(shapes, n);
      return kudrenok::error_code;
    }

    for (size_t i = 0; i < n; ++i)
    {
      kudrenok::scaleShape(shapes[i], pos, k);
    }

    kudrenok::printShapes(shapes, n);
  }
  catch (const std::exception& e)
  {
    std::cerr << "Error: " << e.what() << "\n";
    kudrenok::deleteShapes(shapes, n);
    return kudrenok::error_code;
  }

  kudrenok::deleteShapes(shapes, n);
  return kudrenok::success_code;
}

