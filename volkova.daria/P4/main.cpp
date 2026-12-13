#include <iostream>
#include <new>

namespace volkova {

  size_t getLength(const char* str) noexcept;
  char* appendDigits(char* dest, const char* src1, const char* src2) noexcept;
  char* readLine(std::istream& in);

}

int main()
{
  const char* const second = "g1h2k";

  char* input_str = nullptr;
  char* result_str = nullptr;

  try {
    input_str = volkova::readLine(std::cin);

    if (input_str[0] == '\0') {
      delete[] input_str;
      std::cerr << "Empty input\n";
      return 1;
    }

    const size_t len1 = volkova::getLength(input_str);
    const size_t len2 = volkova::getLength(second);

    result_str = new char[len1 + len2 + 1];

    volkova::appendDigits(result_str, input_str, second);

    std::cout << result_str << '\n';

    delete[] input_str;
    delete[] result_str;
    return 0;
  } catch (const std::bad_alloc&) {
    delete[] input_str;
    delete[] result_str;
    std::cerr << "Unable to allocate dynamic memory\n";
    return 1;
  }
}

namespace volkova {

  size_t getLength(const char* str) noexcept
  {
    if (str == nullptr) {
      return 0;
    }
    size_t length = 0;
    while (str[length] != '\0') {
      ++length;
    }
    return length;
  }

  char* appendDigits(char* dest, const char* src1, const char* src2) noexcept
  {
    if (dest == nullptr || src1 == nullptr || src2 == nullptr) {
      return dest;
    }

    char* target = dest;

    while (*src1 != '\0') {
      *target = *src1;
      ++src1;
      ++target;
    }

    while (*src2 != '\0') {
      if (*src2 >= '0' && *src2 <= '9') {
        *target = *src2;
        ++target;
      }
      ++src2;
    }

    *target = '\0';
    return dest;
  }

  char* readLine(std::istream& in)
  {
    constexpr size_t initial_capacity = 16;
    size_t capacity = initial_capacity;
    size_t size = 0;
    char* buffer = new char[capacity];

    char ch = '\0';
    while (in.get(ch)) {
      if (ch == '\n') {
        break;
      }

      if (size + 1 >= capacity) {
        const size_t new_capacity = capacity * 2;
        char* new_buffer = nullptr;
        try {
          new_buffer = new char[new_capacity];
        } catch (...) {
          delete[] buffer;
          throw;
        }

        for (size_t i = 0; i < size; ++i) {
          new_buffer[i] = buffer[i];
        }

        delete[] buffer;
        buffer = new_buffer;
        capacity = new_capacity;
      }

      buffer[size++] = ch;
    }

    buffer[size] = '\0';
    return buffer;
  }

}
