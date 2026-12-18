#include <cctype>
#include <cstddef>
#include <iostream>
#include <new>

namespace erarslan {

  std::size_t const kInitialCapacity = 16;
  std::size_t const kAlphabetSize = 26;
  std::size_t const kLatTwoBufferSize = kAlphabetSize + 1;
  char const* const kSecondString = "def ghk";

  char* extendString(char const* source, std::size_t size, std::size_t new_capacity)
  {
    char* const result = new (std::nothrow) char[new_capacity];
    if (result == nullptr) {
      return nullptr;
    }
    char const* from = source;
    char const* const end = source + size;
    char* to = result;
    while (from != end) {
      *to = *from;
      ++to;
      ++from;
    }
    return result;
  }

  char* readLine(std::istream& input, std::size_t* length)
  {
    std::ios_base::fmtflags const old_flags = input.flags();
    std::size_t capacity = kInitialCapacity;
    std::size_t size = 0;
    char* buffer = new (std::nothrow) char[capacity];
    if (buffer == nullptr) {
      input.flags(old_flags);
      return nullptr;
    }

    char symbol = '\0';
    input >> std::noskipws;
    while (input >> symbol && symbol != '\n') {
      if (size + 1 == capacity) {
        std::size_t const new_capacity = capacity * 2;
        char* const extended = extendString(buffer, size, new_capacity);
        delete[] buffer;
        if (extended == nullptr) {
          input.flags(old_flags);
          return nullptr;
        }
        buffer = extended;
        capacity = new_capacity;
      }
      *(buffer + size) = symbol;
      ++size;
    }
    *(buffer + size) = '\0';
    *length = size;
    input.flags(old_flags);
    return buffer;
  }

  char* removeLatinLetters(char const* source, char* destination)
  {
    char* to = destination;
    for (char const* from = source; *from != '\0'; ++from) {
      if (!std::isalpha(static_cast< unsigned char >(*from))) {
        *to = *from;
        ++to;
      }
    }
    *to = '\0';
    return destination;
  }

  void markLatinLetters(char const* text, int* seen)
  {
    for (char const* current = text; *current != '\0'; ++current) {
      unsigned char const symbol = static_cast< unsigned char >(*current);
      if (std::isalpha(symbol)) {
        *(seen + (std::tolower(symbol) - 'a')) = 1;
      }
    }
  }

  char* uniteLatinLetters(char const* first, char const* second, char* destination)
  {
    int seen[kAlphabetSize] = {};
    markLatinLetters(first, seen);
    markLatinLetters(second, seen);

    char* to = destination;
    char letter = 'a';
    for (int const* mark = seen; mark != seen + kAlphabetSize; ++mark) {
      if (*mark != 0) {
        *to = letter;
        ++to;
      }
      ++letter;
    }
    *to = '\0';
    return destination;
  }

  int run()
  {
    std::size_t length = 0;
    char* const input = readLine(std::cin, &length);
    if (input == nullptr) {
      std::cerr << "Error: cannot allocate memory for the input string\n";
      return 1;
    }
    if (length == 0 && std::cin.eof()) {
      delete[] input;
      std::cerr << "Error: no input string\n";
      return 1;
    }

    char* const without_latin = new (std::nothrow) char[length + 1];
    char* const latin_letters = new (std::nothrow) char[kLatTwoBufferSize];
    if (without_latin == nullptr || latin_letters == nullptr) {
      delete[] without_latin;
      delete[] latin_letters;
      delete[] input;
      std::cerr << "Error: cannot allocate memory for the result\n";
      return 1;
    }

    std::cout << removeLatinLetters(input, without_latin) << '\n';
    std::cout << uniteLatinLetters(input, kSecondString, latin_letters) << '\n';

    delete[] without_latin;
    delete[] latin_letters;
    delete[] input;
    return 0;
  }

}

int main()
{
  return erarslan::run();
}
