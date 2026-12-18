#include <iostream>
#include <stdexcept>
#include <utility>

#include "square.hpp"
#include "diamond.hpp"
#include "composite-shape.hpp"

int main()
{
  using namespace chacha;

  const double sq_side = 5.0;
  const point_t sq_pos = {0.0, 0.0};
  const double dm_h_diag = 4.0;
  const double dm_v_diag = 6.0;
  const point_t dm_pos = {10.0, 10.0};

  try
  {
    CompositeShape composite;
    composite.append(new Square(sq_side, sq_pos));
    composite.append(new Diamond(dm_h_diag, dm_v_diag, dm_pos));

    double x = 0.0;
    double y = 0.0;
    double scale = 1.0;

    if (!(std::cin >> x >> y >> scale))
    {
      std::cout << "Square area: " << composite.first()->getArea() << "\n";
      std::cout << "Diamond area: " << composite.last()->getArea() << "\n";
      throw std::invalid_argument("Error: invalid input");
    }

    if (scale <= 0)
    {
      std::cout << "Square area: " << composite.first()->getArea() << "\n";
      std::cout << "Diamond area: " << composite.last()->getArea() << "\n";
      throw std::invalid_argument("Error: scale must be positive");
    }

    composite.scale(scale);
    composite.move({x, y});

    std::cout << "Square area: " << composite.first()->getArea() << "\n";
    std::cout << "Diamond area: " << composite.last()->getArea() << "\n";
  }
  catch (const std::exception& e)
  {
    std::cerr << e.what() << "\n";
    return 1;
  }

  return 0;
}
