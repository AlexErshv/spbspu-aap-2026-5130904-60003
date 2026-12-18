#include <iostream>
#include <cctype>

namespace ershov
{
  void findMissing(const int* counts, size_t alphabet_size)
  {
    for (size_t i = 0; i < alphabet_size; ++i)
    {
      if (counts[i] == 0)
      {
        std::cout << static_cast< char >('a' + i);
      }
    }
    std::cout << "\n";
  }

  void topThree(const int* counts, size_t alphabet_size)
  {
    int top1 = 0;
    int top2 = 0;
    int top3 = 0;
    char c1 = 0;
    char c2 = 0;
    char c3 = 0;

    for (size_t i = 0; i < alphabet_size; ++i)
    {
      const char current = static_cast< char >('a' + i);
      if (counts[i] > top1)
      {
        top3 = top2;
        top2 = top1;
        top1 = counts[i];
        c3 = c2;
        c2 = c1;
        c1 = current;
      }
      else if (counts[i] > top2)
      {
        top3 = top2;
        top2 = counts[i];
        c3 = c2;
        c2 = current;
      }
      else if (counts[i] > top3)
      {
        top3 = counts[i];
        c3 = current;
      }
    }

    if (c1 > c2)
    {
      const char tmp = c1;
      c1 = c2;
      c2 = tmp;
    }
    if (c2 > c3)
    {
      const char tmp = c2;
      c2 = c3;
      c3 = tmp;
    }
    if (c1 > c2)
    {
      const char tmp = c1;
      c1 = c2;
      c2 = tmp;
    }

    std::cout << c1 << c2 << c3 << "\n";
  }
}

int main()
{
  const size_t alphabet_size = 26;
  int counts[alphabet_size] = {};
  size_t unique_letters = 0;
  char ch = 0;

  while (std::cin.get(ch) && ch != '\n')
  {
    const unsigned char uch = static_cast< unsigned char >(ch);
    if (std::isalpha(uch))
    {
      const char lower = static_cast< char >(std::tolower(uch));
      const size_t idx = static_cast< size_t >(lower - 'a');
      if (counts[idx] == 0)
      {
        unique_letters++;
      }
      counts[idx]++;
    }
  }

  if (unique_letters < 3)
  {
    std::cerr << "Invalid input: incorrect input\n";
    return 1;
  }

  ershov::findMissing(counts, alphabet_size);
  ershov::topThree(counts, alphabet_size);

  return 0;
}
