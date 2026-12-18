#include "../common/base-types.hpp"
#include "../common/rectangle.hpp"
#include "../common/concave.hpp"
#include "../common/ellipse.hpp"
#include "composite-methods.hpp"
#include "composite-shape.hpp"

#include <iostream>
#include <stdexcept>
#include <exception>

int main()
{
  khaustov::Shape* rectangle = nullptr;
  khaustov::Shape* concave = nullptr;
  khaustov::Shape* ellipse = nullptr;
  int result = 0;

  try
  {
    khaustov::point_t point_from_user{};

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
    if (std::cin.fail() || factor <= 0)
    {
      throw std::invalid_argument("Incorrect data");
    }

    const double rectangleWidth = 4.0;
    const double rectangleHeight = 5.2;
    const khaustov::point_t rectangleCenter = {3.0, 8.7};
    rectangle = new khaustov::Rectangle(rectangleWidth, rectangleHeight, rectangleCenter);

    const khaustov::point_t concaveP1 = {0.0, 0.0};
    const khaustov::point_t concaveP2 = {4.0, 0.0};
    const khaustov::point_t concaveP3 = {1.0, 1.0};
    const khaustov::point_t concaveP4 = {0.0, 4.0};
    concave = new khaustov::Concave(concaveP1, concaveP2, concaveP3, concaveP4);

    const khaustov::point_t ellipseCenter = {-4.0, 5.0};
    const double ellipseRadiusX = 6.0;
    const double ellipseRadiusY = 9.0;
    ellipse = new khaustov::Ellipse(ellipseCenter, ellipseRadiusX, ellipseRadiusY);

    khaustov::CompositeShape figures;
    figures.append(*rectangle);
    figures.preappend(*ellipse);
    figures.add(*concave, 1);

    std::cout << "\nBefore scaling:\n";
    khaustov::printInfo(figures);

    khaustov::scaleShapes(figures, point_from_user, factor);

    std::cout << "After scaling:\n";
    khaustov::printInfo(figures);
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

  delete rectangle;
  delete concave;
  delete ellipse;

  return result;
}
