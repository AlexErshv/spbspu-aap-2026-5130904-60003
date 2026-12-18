#ifndef BASE_TYPES_HPP
#define BASE_TYPES_HPP

namespace khaustov
{
  struct point_t
  {
    double x;
    double y;
  };

  struct rectangle_t
  {
    double width;
    double height;
    point_t center;
  };
}

#endif
