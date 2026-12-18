#include <cstddef>
#include <iostream>
#include <exception>
#include <stdexcept>

#include "../common/rectangle.hpp"
#include "../common/rubber.hpp"
#include "../common/somov.hpp"
#include "../common/triangle.hpp"

void printShapesInfo(const somov::Shape* const* shapes, std::size_t count)
{
  double full_area = 0.0;
  for (std::size_t i = 0; i < count; ++i)
  {
    std::cout << "Shape " << (i + 1) << " area: " << shapes[i]->getArea() << "\n";
    std::cout << "Frame rectangle: ";
    somov::printRectangle(shapes[i]->getFrameRect());
    full_area += shapes[i]->getArea();
  }
  std::cout << "Full area: " << full_area << "\n";

  const somov::rectangle_t bigFrame = somov::getBigFrameRect(shapes, count);
  std::cout << "Big frame Rectangle: ";
  somov::printRectangle(bigFrame);
}

void deleteShapes(somov::Shape** shapes, std::size_t count)
{
  for (std::size_t i = 0; i < count; ++i)
  {
    delete shapes[i];
    shapes[i] = nullptr;
  }
}

int main()
{
  const std::size_t shapeCount = 3;
  somov::point_t scale_dot{0.0, 0.0};
  double factor = 0.0;
  somov::Shape* shapes[shapeCount] = {nullptr, nullptr, nullptr};

  const double width_r = 10.0;
  const double height_r = 20.0;
  const somov::point_t center_r = {0.0, 0.0};

  const somov::point_t a_t = {1.0, 0.0};
  const somov::point_t b_t = {2.0, 0.0};
  const somov::point_t c_t = {0.0, 4.0};

  const double r1 = 10.0;
  const double r2 = 5.0;
  const somov::point_t center_rub = {3.0, 3.0};
  const double dx = 2.0;
  const double dy = 2.0;

  std::cin >> scale_dot.x >> scale_dot.y >> factor;
  if (!std::cin)
  {
    shapes[0] = new somov::Rectangle(width_r, height_r, center_r);
    shapes[1] = new somov::Triangle(a_t, b_t, c_t);
    shapes[2] = new somov::Rubber(r1, r2, center_rub, dx, dy);

    printShapesInfo(shapes, shapeCount);
    deleteShapes(shapes, shapeCount);
    std::cerr << "ERROR: Incorrect input!\n";
    return somov::incorrectParam;
  }

  try
  {
    shapes[0] = new somov::Rectangle(width_r, height_r, center_r);
    shapes[1] = new somov::Triangle(a_t, b_t, c_t);
    shapes[2] = new somov::Rubber(r1, r2, center_rub, dx, dy);

    printShapesInfo(shapes, shapeCount);
    for (std::size_t i = 0; i < shapeCount; ++i)
    {
      somov::scaleByDot(*shapes[i], scale_dot, factor);
    }
    std::cout << "\n";

    printShapesInfo(shapes, shapeCount);
    std::cout << "\n";
  }
  catch (const std::invalid_argument& e)
  {
    std::cerr << e.what() << "\n";
    deleteShapes(shapes, shapeCount);
    return somov::incorrectParam;
  }
  catch (const std::bad_alloc&)
  {
    std::cerr << "ERROR: Bad alloc!";
    deleteShapes(shapes, shapeCount);
    return somov::internalError;
  }
  catch (const std::exception& e)
  {
    std::cerr << "ERROR: " << e.what() << "\n";
    deleteShapes(shapes, shapeCount);
    return somov::internalError;
  }

  deleteShapes(shapes, shapeCount);
  return somov::correctExit;
}
