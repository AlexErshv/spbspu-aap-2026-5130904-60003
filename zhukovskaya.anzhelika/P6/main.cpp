#include <iostream>
#include <stdexcept>
#include <cstddef>
#include <new>
#include "../common/ellipse.hpp"
#include "../common/rectangle.hpp"
#include "../common/triangle.hpp"
#include "composite-shape.hpp"
namespace zhukovskaya
{
  const double div_two = 2.0;
  void scaleShape(Shape& shape, const point_t& start, double ratio)
  {
    const point_t pos_start = shape.getFrameRect().pos;
    shape.move(start);
    const point_t pos_finish = shape.getFrameRect().pos;
    shape.scale(ratio);

    const double dx = (pos_start.x - pos_finish.x) * ratio;
    const double dy = (pos_start.y - pos_finish.y) * ratio;
    shape.move(dx, dy);
  }

  rectangle_t getTotalFrame(const CompositeShape& composite)
  {
    if (composite.empty())
    {
      throw std::logic_error("CompositeShape is empty");
    }

    const rectangle_t start_pnt = composite.get(0).getFrameRect();
    double minx = start_pnt.pos.x - start_pnt.width / div_two;
    double maxx = start_pnt.pos.x + start_pnt.width / div_two;
    double miny = start_pnt.pos.y - start_pnt.height / div_two;
    double maxy = start_pnt.pos.y + start_pnt.height / div_two;

    for (size_t i = 1; i < composite.size(); ++i)
    {
      const rectangle_t s_pnt = composite.get(i).getFrameRect();
      const double s_minx = s_pnt.pos.x - s_pnt.width / div_two;
      const double s_maxx = s_pnt.pos.x + s_pnt.width / div_two;
      const double s_miny = s_pnt.pos.y - s_pnt.height / div_two;
      const double s_maxy = s_pnt.pos.y + s_pnt.height / div_two;

      minx = std::min(minx, s_minx);
      maxx = std::max(maxx, s_maxx);
      miny = std::min(miny, s_miny);
      maxy = std::max(maxy, s_maxy);
    }

    const double total_width = maxx - minx;
    const double total_height = maxy - miny;
    const double center_x = minx + (total_width / div_two);
    const double center_y = miny + (total_height / div_two);
    const point_t total_pos = {center_x, center_y};
    return {total_width, total_height, total_pos};
  }

  void printInfo(const CompositeShape& composite)
  {
    double total_area = 0.0;
    for (size_t i = 0; i < composite.size(); ++i)
    {
      const double area = composite.get(i).getArea();
      total_area += area;
      const rectangle_t rect_frame = composite.get(i).getFrameRect();

      std::cout << "Shape " << (i + 1) << ":\n";
      std::cout << "area = " << area << "\n";
      std::cout << "frame: width = " << rect_frame.width;
      std::cout << ", height = " << rect_frame.height;
      std::cout << ", center = (" << rect_frame.pos.x << ", " << rect_frame.pos.y << ")\n";
    }

    std::cout << "Total area: " << total_area << "\n";
    const rectangle_t total_frame = getTotalFrame(composite);

    std::cout << "total frame: width = " << total_frame.width;
    std::cout << ", height = " << total_frame.height;
    std::cout << ", center = (" << total_frame.pos.x << ", " << total_frame.pos.y << ")\n";
  }

  void appendSafe(CompositeShape& comp, Shape* shape)
  {
    try
    {
      comp.append(shape);
    }
    catch (...)
    {
      delete shape;
      throw;
    }
  }
}

int main()
{
  try
  {
    const double r_width = 6.0;
    const double r_height = 10.0;
    const zhukovskaya::point_t r_pos = {2.0, 2.0};

    const double ell_rx = 4.0;
    const double ell_ry = 2.0;
    const zhukovskaya::point_t ell_pos = {0.0, 0.0};

    const zhukovskaya::point_t triangle_a = {-10.0, -2.0};
    const zhukovskaya::point_t triangle_b = {-5.0, -10.0};
    const zhukovskaya::point_t triangle_c = {0.0, 1.0};

    zhukovskaya::CompositeShape comp;
    zhukovskaya::appendSafe(comp, new zhukovskaya::Rectangle(r_width, r_height, r_pos));
    zhukovskaya::appendSafe(comp, new zhukovskaya::Ellipse(ell_rx, ell_ry, ell_pos));
    zhukovskaya::appendSafe(comp, new zhukovskaya::Triangle(triangle_a, triangle_b, triangle_c));

    zhukovskaya::printInfo(comp);

    zhukovskaya::point_t center = {0.0, 0.0};
    double ratio = 0.0;

    if (!(std::cin >> center.x >> center.y >> ratio))
    {
      std::cerr << "error: invalid input";
      return 1;
    }

    if (ratio <= 0.0)
    {
      std::cerr << "error: ratio must be > 0";
      return 1;
    }

    for (size_t i = 0; i < comp.size(); ++i)
    {
      zhukovskaya::scaleShape(comp.get(i), center, ratio);
    }
    zhukovskaya::printInfo(comp);
  }
  catch (const std::exception& e)
  {
    std::cerr << e.what();
    return 2;
  }
  catch (...)
  {
    std::cerr << "undefinded error";
    return 3;
  }
  return 0;
}
