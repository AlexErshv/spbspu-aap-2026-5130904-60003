#include <iostream>
#include <stdexcept>
#include "../common/rectangle.hpp"
#include "../common/xquare.hpp"
#include "../common/bubble.hpp"
#include "composite-shape.hpp"

namespace kudrenok
{
  const int success_code = 0;
  const int error_code = 1;
  const size_t one = 1;
  const size_t shapes_count = 3;

  void deleteShapes(Shape* const* shapes, size_t count) noexcept
  {
    if (!shapes)
    {
      return;
    }
    for (size_t i = 0; i < count; ++i)
    {
      delete shapes[i];
    }
  }

  void scaleComposite(CompositeShape& comp, const point_t& pos, double k)
  {
    if (k <= 0.0)
    {
      throw std::invalid_argument("Invalid scale");
    }

    const rectangle_t r1 = comp.getFrameRect();
    comp.move(pos);
    const rectangle_t r2 = comp.getFrameRect();

    const double dx = (r1.pos.x - r2.pos.x) * k;
    const double dy = (r1.pos.y - r2.pos.y) * k;

    comp.scale(k);
    comp.move(dx, dy);
  }

  void printComposite(const CompositeShape& comp)
  {
    for (size_t i = 0; i < comp.size(); ++i)
    {
      const Shape& s = comp.get(i);
      const double area = s.getArea();
      const rectangle_t box = s.getFrameRect();

      std::cout << "Shape " << i + one << ": area = " << area << "\n";
      std::cout << "Frame: w = " << box.width << ", h = " << box.height;
      std::cout << ", pos = (" << box.pos.x << ", " << box.pos.y << ")\n";
    }

    const rectangle_t res = comp.getFrameRect();
    std::cout << "Total area = " << comp.getArea() << "\n";
    std::cout << "Total frame: w = " << res.width << ", h = " << res.height;
    std::cout << ", pos = (" << res.pos.x << ", " << res.pos.y << ")\n";
  }
}

int main()
{
  const double rect_w = 4.0;
  const double rect_h = 2.0;
  const kudrenok::point_t rect_pos = {1.0, 1.0};

  const double xq_side = 2.0;
  const kudrenok::point_t xq_pos = {-2.0, 3.0};

  const kudrenok::point_t bub_cpos = {0.0, 0.0};
  const double bub_rad = 5.0;
  const kudrenok::point_t bub_pos = {1.0, 2.0};

  kudrenok::Shape* raw_shapes[kudrenok::shapes_count] = {nullptr, nullptr, nullptr};

  try
  {
    raw_shapes[0] = new kudrenok::Rectangle(rect_w, rect_h, rect_pos);
    raw_shapes[kudrenok::one] = new kudrenok::Xquare(xq_side, xq_pos);
    raw_shapes[kudrenok::one + kudrenok::one] = new kudrenok::Bubble(bub_cpos, bub_rad, bub_pos);

    kudrenok::CompositeShape comp;
    for (size_t i = 0; i < kudrenok::shapes_count; ++i)
    {
      comp.append(raw_shapes[i]);
    }

    kudrenok::printComposite(comp);

    kudrenok::point_t pos{0.0, 0.0};
    double k = 1.0;
    if (!(std::cin >> pos.x >> pos.y >> k) || k <= 0.0)
    {
      std::cerr << "Error: invalid input\n";
      kudrenok::deleteShapes(raw_shapes, kudrenok::shapes_count);
      return kudrenok::error_code;
    }

    kudrenok::scaleComposite(comp, pos, k);
    kudrenok::printComposite(comp);
  }
  catch (const std::exception& e)
  {
    kudrenok::deleteShapes(raw_shapes, kudrenok::shapes_count);
    std::cerr << "Error: " << e.what() << "\n";
    return kudrenok::error_code;
  }

  kudrenok::deleteShapes(raw_shapes, kudrenok::shapes_count);
  return kudrenok::success_code;
}

