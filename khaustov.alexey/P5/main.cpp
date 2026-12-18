#include "../common/base-types.hpp"
#include "../common/rectangle.hpp"
#include "../common/concave.hpp"
#include "../common/ellipse.hpp"
#include "../common/methods.hpp"
#include "../common/shape.hpp"

#include <cstddef>
#include <iostream>
#include <stdexcept>
#include <exception>

int main()
{
  const size_t figuresCount = 3;
  khaustov::Shape* figures[figuresCount] = {};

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
    figures[0] = new khaustov::Rectangle(rectangleWidth, rectangleHeight, rectangleCenter);

    const khaustov::point_t concaveP1 = {0.0, 0.0};
    const khaustov::point_t concaveP2 = {4.0, 0.0};
    const khaustov::point_t concaveP3 = {1.0, 1.0};
    const khaustov::point_t concaveP4 = {0.0, 4.0};
    figures[1] = new khaustov::Concave(concaveP1, concaveP2, concaveP3, concaveP4);

    const khaustov::point_t ellipseCenter = {-4.0, 5.0};
    const double ellipseRadiusX = 6.0;
    const double ellipseRadiusY = 9.0;
    figures[2] = new khaustov::Ellipse(ellipseCenter, ellipseRadiusX, ellipseRadiusY);

    std::cout << "\n";

    std::cout << "Before scaling: \n";
    khaustov::printInfo(figures, figuresCount);

    khaustov::scaleShapes(figures, figuresCount, point_from_user, factor);

    std::cout << "After scaling: \n";
    khaustov::printInfo(figures, figuresCount);
  }
  catch (const std::invalid_argument& e)
  {
    std::cerr << "Error: " << e.what() << "\n";
    khaustov::deleteFigures(figures, figuresCount);
    return 1;
  }
  catch (const std::exception& e)
  {
    std::cerr << "Error: " << e.what() << "\n";
    khaustov::deleteFigures(figures, figuresCount);
    return 2;
  }

  khaustov::deleteFigures(figures, figuresCount);

  return 0;
}
