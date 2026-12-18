#include <iostream>
#include <stdexcept>

#include "square.hpp"
#include "diamond.hpp"

int main()
{
  using namespace chacha;

  const double sq_side = 5.0;
  const point_t sq_pos = {0.0, 0.0};
  const double dm_h_diag = 4.0;
  const double dm_v_diag = 6.0;
  const point_t dm_pos = {1.0, 1.0};

  Shape* shapes[2];
  shapes[0] = nullptr;
  shapes[1] = nullptr;

  try
  {
    shapes[0] = new Square(sq_side, sq_pos);
    shapes[1] = new Diamond(dm_h_diag, dm_v_diag, dm_pos);

    double x = 0.0;
    double y = 0.0;
    double scale = 1.0;

    if (!(std::cin >> x >> y >> scale))
    {
      std::cout << "Square area: " << shapes[0]->getArea() << "\n";
      std::cout << "Diamond area: " << shapes[1]->getArea() << "\n";
      throw std::invalid_argument("Error: invalid input");
    }

    if (scale <= 0)
    {
      std::cout << "Square area: " << shapes[0]->getArea() << "\n";
      std::cout << "Diamond area: " << shapes[1]->getArea() << "\n";
      throw std::invalid_argument("Error: scale must be positive");
    }

    for (int i = 0; i < 2; ++i)
    {
      shapes[i]->scale(scale);
    }

    std::cout << "Square area: " << shapes[0]->getArea() << "\n";
    std::cout << "Diamond area: " << shapes[1]->getArea() << "\n";
  }
  catch (const std::exception& e)
  {
    for (int i = 0; i < 2; ++i)
    {
      delete shapes[i];
    }
    std::cerr << e.what() << "\n";
    return 1;
  }

  for (int i = 0; i < 2; ++i)
  {
    delete shapes[i];
  }

  return 0;
}
