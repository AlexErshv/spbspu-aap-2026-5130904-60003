#include <cstddef>
#include <cstring>
#include <iostream>
#include <new>

namespace kovalenko {
  const int memory_error_code = 1;
  const int input_error_code = 2;

  const std::size_t symbols_count = 256;
  const std::size_t top_count = 3;
  const std::size_t start_capacity = 16;

  static char* copyCommonSymbols(char* result, const char* first, const char* second)
  {
    std::size_t length = 0;
    for (std::size_t i = 0; first[i] != '\0'; ++i) {
      if (std::strchr(second, first[i]) != nullptr) {
        result[length] = first[i];
        ++length;
      }
    }
    result[length] = '\0';
    return result;
  }

  static std::size_t findMostFrequent(const std::size_t* counts)
  {
    std::size_t best = 0;
    for (std::size_t symbol = 1; symbol < symbols_count; ++symbol) {
      if (counts[symbol] > counts[best]) {
        best = symbol;
      }
    }
    return best;
  }

  static char* copyTopFrequentSymbols(char* result, const char* source)
  {
    std::size_t counts[symbols_count] = {};
    for (std::size_t i = 0; source[i] != '\0'; ++i) {
      const unsigned char symbol = static_cast< unsigned char >(source[i]);
      if (symbol != ' ') {
        ++counts[symbol];
      }
    }

    bool is_top[symbols_count] = {};
    for (std::size_t i = 0; i < top_count; ++i) {
      const std::size_t best = findMostFrequent(counts);
      if (counts[best] > 0) {
        is_top[best] = true;
        counts[best] = 0;
      }
    }

    std::size_t length = 0;
    for (std::size_t symbol = 0; symbol < symbols_count; ++symbol) {
      if (is_top[symbol]) {
        result[length] = static_cast< char >(symbol);
        ++length;
      }
    }
    result[length] = '\0';
    return result;
  }

  static char* readLine(std::istream& input)
  {
    std::size_t capacity = start_capacity;
    char* line = new char[capacity];
    std::size_t length = 0;
    char symbol = '\0';
    while (input.get(symbol) && (symbol != '\n')) {
      if ((length + 1) == capacity) {
        capacity *= 2;
        char* new_line = nullptr;
        try {
          new_line = new char[capacity];
        } catch (const std::bad_alloc&) {
          delete[] line;
          throw;
        }
        for (std::size_t i = 0; i < length; ++i) {
          new_line[i] = line[i];
        }
        delete[] line;
        line = new_line;
      }
      line[length] = symbol;
      ++length;
    }
    line[length] = '\0';
    return line;
  }
}

int main()
{
  char* line = nullptr;
  char* common = nullptr;
  try {
    line = kovalenko::readLine(std::cin);
    if (std::cin.bad() || (std::cin.eof() && (line[0] == '\0'))) {
      std::cerr << "Error: cannot read input\n";
      delete[] line;
      return kovalenko::input_error_code;
    }

    common = new char[std::strlen(line) + 1];
    kovalenko::copyCommonSymbols(common, line, "abc ef");
    std::cout << common << "\n";

    char top[kovalenko::top_count + 1] = {};
    kovalenko::copyTopFrequentSymbols(top, line);
    std::cout << top << "\n";
  } catch (const std::bad_alloc&) {
    std::cerr << "Error: not enough memory\n";
    delete[] common;
    delete[] line;
    return kovalenko::memory_error_code;
  }
  delete[] common;
  delete[] line;
  return 0;
}
