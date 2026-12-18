#include "../common/base-types.hpp"
#include "../common/rectangle.hpp"
#include "../common/rubber.hpp"
#include "../common/triangle.hpp"
#include "complexfig.hpp"
#include "../common/somov.hpp"

#include <iostream>
#include <stdexcept>

int main()
{
  somov::Shape* rect = nullptr;
  somov::Shape* rubb = nullptr;
  somov::Shape* tria = nullptr;

  try
  {
    somov::point_t get_point{};

    std::cout << "Please, enter the point: ";
    std::cin >> get_point.x >> get_point.y;
    if (std::cin.fail())
    {
      throw std::invalid_argument("Incorrect input!");
    }

    double factor = 0.0;
    std::cout << "Enter factor: ";
    std::cin >> factor;
    if (std::cin.fail() || factor <= 0)
    {
      throw std::invalid_argument("Incorrect factor!");
    }

    const double rect_w = 5.0;
    const double rect_h = 4.0;
    const somov::point_t rect_c = {1.0, 2.0};
    rect = new somov::Rectangle(rect_w, rect_h, rect_c);

    const double max_r = 5.0;
    const double min_r = 3.0;
    const somov::point_t rubb_c = {1.0, 2.0};
    const double dx = 0.5;
    const double dy = 0.5;
    rubb = new somov::Rubber(min_r, max_r, rubb_c, dx, dy);

    const somov::point_t a = {0.0, 2.0};
    const somov::point_t b = {5.0, 0.0};
    const somov::point_t c = {3.0, 3.0};
    tria = new somov::Triangle(a, b, c);

    somov::Figure figure;
    figure.preappend(*rect);
    figure.append(*tria);
    figure.add(*rubb, 1);

    std::cout << "Before:\n";
    somov::printInformation(figure);

    somov::scaleShapes(figure, get_point, factor);
    std::cout << "After:\n";

    somov::printInformation(figure);
  }
  catch (std::invalid_argument& e)
  {
    std::cerr << e.what() << "\n";
    delete rect;
    delete tria;
    delete rubb;
    return somov::incorrectParam;
  }
  catch (std::exception& e)
  {
    std::cerr << e.what();
    delete rect;
    delete tria;
    delete rubb;
    return somov::internalError;
  }
  delete rect;
  delete tria;
  delete rubb;
  return somov::correctExit;
}
