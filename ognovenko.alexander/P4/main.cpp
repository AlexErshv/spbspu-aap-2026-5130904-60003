#include <cctype>
#include <climits>
#include <iostream>
#include <new>

namespace ognovenko
{
  constexpr int alphabet_size = 26;
  constexpr int initial_capacity = 16;
  constexpr int missing_capacity = alphabet_size + 1;

  char *resizeInput(const char *const input, int length, int new_capacity)
  {
    char *const new_input = new (std::nothrow) char[new_capacity];

    if (new_input == nullptr)
    {
      return nullptr;
    }

    for (int i = 0; i <= length; ++i)
    {
      *(new_input + i) = *(input + i);
    }

    return new_input;
  }

  int hasAdjacentEqual(const char *const str, int length)
  {
    for (int i = 1; i < length; ++i)
    {
      if (*(str + i) == *(str + (i - 1)))
      {
        return 1;
      }
    }

    return 0;
  }

  int buildMissingLetters(const char *const str, int str_length, char *const result)
  {
    int present[alphabet_size] = {};

    for (int i = 0; i < str_length; ++i)
    {
      const int ch = std::tolower(static_cast< unsigned char >(*(str + i)));

      if (ch >= 'a' && ch <= 'z')
      {
        *(present + (ch - 'a')) = 1;
      }
    }

    int length = 0;

    for (int i = 0; i < alphabet_size; ++i)
    {
      if (*(present + i) == 0)
      {
        *(result + length) = static_cast< char >('a' + i);
        ++length;
      }
    }

    *(result + length) = '\0';
    return length;
  }
}

int main()
{
  int capacity = ognovenko::initial_capacity;
  int length = 0;
  char *input = new (std::nothrow) char[capacity];

  if (input == nullptr)
  {
    std::cerr << "Error: not enough memory\n";
    return 1;
  }

  while (true)
  {
    const int ch = std::cin.get();

    if (ch == '\n' || ch == std::char_traits< char >::eof())
    {
      break;
    }

    if (length == capacity - 1)
    {
      if (capacity > INT_MAX / 2)
      {
        delete[] input;
        std::cerr << "Error: not enough memory\n";
        return 1;
      }

      const int new_capacity = capacity * 2;
      char *const new_input = ognovenko::resizeInput(input, length, new_capacity);

      if (new_input == nullptr)
      {
        delete[] input;
        std::cerr << "Error: not enough memory\n";
        return 1;
      }

      delete[] input;
      input = new_input;
      capacity = new_capacity;
    }

    *(input + length) = static_cast< char >(ch);
    ++length;
    *(input + length) = '\0';
  }

  if (std::cin.eof() && length == 0)
  {
    delete[] input;
    std::cerr << "Error: empty input\n";
    return 1;
  }

  if (length > 0 && *(input + length - 1) == '\r')
  {
    --length;
  }

  *(input + length) = '\0';

  char *const missing = new (std::nothrow) char[ognovenko::missing_capacity];

  if (missing == nullptr)
  {
    delete[] input;
    std::cerr << "Error: not enough memory\n";
    return 1;
  }

  std::cout << ognovenko::hasAdjacentEqual(input, length) << '\n';
  ognovenko::buildMissingLetters(input, length, missing);
  std::cout << missing << '\n';

  delete[] missing;
  delete[] input;

  return 0;
}
