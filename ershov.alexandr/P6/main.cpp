#include <iostream>
#include <stdexcept>
#include "composite-shape.hpp"

namespace ershov
{
  void scaleCompositeAroundPoint(CompositeShape& composite, const point_t& origin, double factor)
  {
    if (factor <= 0.0)
    {
      throw std::invalid_argument("Scale factor must be positive");
    }
    if (composite.empty())
    {
      return;
    }

    const point_t frame_before = composite.getFrameRect().pos;
    composite.move(origin);
    const point_t frame_at_origin = composite.getFrameRect().pos;

    const double dx = frame_before.x - frame_at_origin.x;
    const double dy = frame_before.y - frame_at_origin.y;

    composite.scale(factor);
    composite.move(dx * factor, dy * factor);
  }

  void printCompositeInfo(const CompositeShape& composite)
  {
    for (size_t i = 0; i < composite.size(); ++i)
    {
      const Shape& current = composite.at(i);
      const double area = current.getArea();
      const rectangle_t frame = current.getFrameRect();

      std::cout << "Shape #" << i + 1 << ": Area = " << area << ", FrameRect = [width: " << frame.width
                << ", height: " << frame.height << ", center: (" << frame.pos.x << ", " << frame.pos.y << ")]\n";
    }

    if (!composite.empty())
    {
      const rectangle_t total_frame = composite.getFrameRect();
      std::cout << "Total Area = " << composite.getArea() << "\n";
      std::cout << "Total FrameRect = [width: " << total_frame.width << ", height: " << total_frame.height
                << ", center: (" << total_frame.pos.x << ", " << total_frame.pos.y << ")]\n";
    }
  }
}

int main()
{
  try
  {
    constexpr double rect_w = 4.0;
    constexpr double rect_h = 2.0;
    constexpr double rect_x = 1.0;
    constexpr double rect_y = 1.0;

    constexpr double ellipse_rx = 3.0;
    constexpr double ellipse_ry = 2.0;
    constexpr double ellipse_x = 0.0;
    constexpr double ellipse_y = -3.0;

    constexpr double bubble_r = 5.0;
    constexpr double bubble_gx = 2.0;
    constexpr double bubble_gy = 2.0;
    constexpr double bubble_fx = 3.0;
    constexpr double bubble_fy = 2.0;

    const ershov::Rectangle rect({rect_w, rect_h, {rect_x, rect_y}});
    const ershov::Ellipse ellipse(ellipse_rx, ellipse_ry, {ellipse_x, ellipse_y});
    const ershov::Bubble bubble(bubble_r, {bubble_gx, bubble_gy}, {bubble_fx, bubble_fy});

    ershov::CompositeShape composite;
    composite.append(&rect);
    composite.append(&bubble);
    composite.add(&ellipse, 1);

    std::cout << "Before scaling:\n";
    ershov::printCompositeInfo(composite);

    double scale_x = 0.0;
    double scale_y = 0.0;
    double factor = 0.0;

    std::cout << "\nEnter scaling center and scale factor: ";
    if (!(std::cin >> scale_x >> scale_y >> factor))
    {
      std::cerr << "Error: Invalid input format\n";
      return 1;
    }

    if (factor <= 0.0)
    {
      std::cerr << "Error: Scale factor must be positive\n";
      return 1;
    }

    const ershov::point_t scale_center = {scale_x, scale_y};
    ershov::scaleCompositeAroundPoint(composite, scale_center, factor);

    std::cout << "\nAfter scaling:\n";
    ershov::printCompositeInfo(composite);
  }
  catch (const std::exception& e)
  {
    std::cerr << "Error: " << e.what() << "\n";
    return 1;
  }

  return 0;
}
