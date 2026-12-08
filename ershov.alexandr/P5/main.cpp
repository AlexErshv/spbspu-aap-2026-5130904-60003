#include <iostream>
#include <iomanip>
#include <algorithm>
#include <stdexcept>
#include "shape.hpp"

void scaleShapeAroundPoint(Shape* shape, const point_t& origin, double factor)
{
  if (factor <= 0.0) {
    throw std::invalid_argument("Scale factor must be positive");
  }

  point_t frameBefore = shape->getFrameRect().pos;
  shape->move(origin);
  point_t frameAtOrigin = shape->getFrameRect().pos;

  double dx = frameAtOrigin.x - frameBefore.x;
  double dy = frameAtOrigin.y - frameBefore.y;

  shape->move(-dx, -dy);
  shape->scale(factor);
  shape->move(dx * (1.0 - factor), dy * (1.0 - factor));
}

rectangle_t getTotalFrameRect(const Shape* const* shapes, size_t count)
{
  rectangle_t first = shapes[0]->getFrameRect();
  double minX = first.pos.x - first.width / 2.0;
  double maxX = first.pos.x + first.width / 2.0;
  double minY = first.pos.y - first.height / 2.0;
  double maxY = first.pos.y + first.height / 2.0;

  for (size_t i = 1; i < count; ++i) {
    rectangle_t r = shapes[i]->getFrameRect();
    minX = std::min(minX, r.pos.x - r.width / 2.0);
    maxX = std::max(maxX, r.pos.x + r.width / 2.0);
    minY = std::min(minY, r.pos.y - r.height / 2.0);
    maxY = std::max(maxY, r.pos.y + r.height / 2.0);
  }

  return {
    maxX - minX,
    maxY - minY,
    { (minX + maxX) / 2.0, (minY + maxY) / 2.0 }
  };
}

void printShapesInfo(const Shape* const* shapes, size_t count)
{
  double totalArea = 0.0;
  for (size_t i = 0; i < count; ++i) {
    double area = shapes[i]->getArea();
    rectangle_t frame = shapes[i]->getFrameRect();
    totalArea += area;

    std::cout << "Shape #" << i + 1 << ": "
              << "Area = " << area << ", "
              << "FrameRect = [width: " << frame.width
              << ", height: " << frame.height
              << ", center: (" << frame.pos.x << ", " << frame.pos.y << ")]\n";
  }

  rectangle_t totalFrame = getTotalFrameRect(shapes, count);
  std::cout << "Total Area = " << totalArea << "\n";
  std::cout << "Total FrameRect = [width: " << totalFrame.width
            << ", height: " << totalFrame.height
            << ", center: (" << totalFrame.pos.x << ", " << totalFrame.pos.y << ")]\n";
}

int main()
{
  std::cout << std::fixed << std::setprecision(3);

  try {
    Rectangle rect({ 4.0, 2.0, { 1.0, 1.0 } });
    Ellipse ellipse(3.0, 2.0, { 0.0, -3.0 });
    Bubble bubble(5.0, { 2.0, 2.0 }, { 3.0, 2.0 });

    const size_t count = 3;
    Shape* shapes[count] = { &rect, &ellipse, &bubble };

    std::cout << "Before scaling:\n";
    printShapesInfo(shapes, count);

    double scaleX = 0.0;
    double scaleY = 0.0;
    double factor = 0.0;

    std::cout << "\nEnter scaling center (x y) and scale factor: ";
    if (!(std::cin >> scaleX >> scaleY >> factor)) {
      std::cerr << "Error: Invalid input format\n";
      return 1;
    }

    if (factor <= 0.0) {
      std::cerr << "Error: Scale factor must be positive\n";
      return 1;
    }

    point_t scaleCenter{ scaleX, scaleY };
    for (size_t i = 0; i < count; ++i) {
      scaleShapeAroundPoint(shapes[i], scaleCenter, factor);
    }

    std::cout << "\nAfter scaling:\n";
    printShapesInfo(shapes, count);

  } catch (const std::exception& e) {
    std::cerr << "Error: " << e.what() << "\n";
    return 1;
  }

  return 0;
}
