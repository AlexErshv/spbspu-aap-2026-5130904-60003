#include "concave.hpp"
#include "methods.hpp"

#include <stdexcept>

namespace khaustov
{
  Concave::Concave(const point_t& p1, const point_t& p2, const point_t& p3, const point_t& p4)
  {
    points_[0] = p1;
    points_[1] = p2;
    points_[2] = p3;
    points_[3] = p4;

    getCenter();
  }

  double Concave::getArea() const
  {
    double area = points_[3].x * points_[0].y - points_[0].x * points_[3].y;
    for (int i = 0; i < 3; i++)
    {
      area += points_[i].x * points_[i + 1].y - points_[i + 1].x * points_[i].y;
    }
    area = khaustov::abs(area) / 2;
    return area;
  }

  rectangle_t Concave::getFrameRect() const
  {
    double x_min = points_[0].x;
    double x_max = points_[0].x;

    double y_min = points_[0].y;
    double y_max = points_[0].y;

    for (size_t i = 0; i < pointsCount; i++)
    {
      x_min = khaustov::min(x_min, points_[i].x);
      x_max = khaustov::max(x_max, points_[i].x);

      y_min = khaustov::min(y_min, points_[i].y);
      y_max = khaustov::max(y_max, points_[i].y);
    }

    const double width = x_max - x_min;
    const double height = y_max - y_min;

    const point_t center = {(x_min + x_max) / 2, (y_min + y_max) / 2};

    rectangle_t frame_rect = {width, height, center};

    return frame_rect;
  }

  point_t Concave::getCenter() const
  {
    point_t center{};
    char turns[pointsCount]{};

    for (size_t i = 0; i < pointsCount; i++)
    {
      const point_t& p1 = points_[(i + pointsCount - 1) % pointsCount];
      const point_t& p2 = points_[i];
      const point_t& p3 = points_[(i + 1) % pointsCount];

      const double vectProd = (p2.x - p1.x) * (p3.y - p2.y) - (p2.y - p1.y) * (p3.x - p2.x);
      turns[i] = khaustov::getSign(vectProd);
    }

    int count_of_pluses = 0;
    int count_of_minuses = 0;
    for (size_t i = 0; i < pointsCount; i++)
    {
      if (turns[i] == '+')
      {
        count_of_pluses++;
      }
      else if (turns[i] == '-')
      {
        count_of_minuses++;
      }
    }

    if (count_of_pluses == 1 && count_of_minuses == 3)
    {
      for (int i = 0; i < 4; i++)
      {
        if (turns[i] == '+')
        {
          center = points_[i];
          break;
        }
      }
    }
    else if (count_of_minuses == 1 && count_of_pluses == 3)
    {
      for (int i = 0; i < 4; i++)
      {
        if (turns[i] == '-')
        {
          center = points_[i];
          break;
        }
      }
    }
    else
    {
      throw std::invalid_argument("Incorrect data");
    }

    return center;
  }

  void Concave::move(const point_t& point)
  {
    const point_t center = getCenter();

    const double dx = point.x - center.x;
    const double dy = point.y - center.y;

    move(dx, dy);
  }

  void Concave::move(double dx, double dy)
  {
    for (size_t i = 0; i < pointsCount; i++)
    {
      points_[i].x += dx;
      points_[i].y += dy;
    }
  }

  void Concave::scale(double factor)
  {
    if (factor <= 0)
    {
      throw std::invalid_argument("Incorrect factor");
    }

    const point_t center = getCenter();

    for (size_t i = 0; i < pointsCount; i++)
    {
      points_[i].x = center.x + (points_[i].x - center.x) * factor;
      points_[i].y = center.y + (points_[i].y - center.y) * factor;
    }
  }

  Shape* Concave::clone() const
  {
    return new Concave(*this);
  }
}
