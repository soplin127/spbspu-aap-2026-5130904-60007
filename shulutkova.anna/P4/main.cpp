#include <iostream>
#include <cstring>
#include <cctype>
namespace shulutkova
{
  int cmnSym(const char* str1, const char* str2, char* dest, size_t num);
}
int main()
{
  const size_t max_size = 1024;
  char input_str[max_size];
  char result_str[max_size];
  const char* const str_2 = "abc_ef";
  std::cin >> std::noskipws;
  char ch = 0;
  size_t i = 0;
  bool too_long = false;
  while (std::cin >> ch && ch != '\n')
  {
    if (i < max_size - 1)
    {
      input_str[i++] = ch;
    }
    else
    {
      too_long = true;
      break;
    }
  }
  if (too_long)
  {
    std::cerr << "Too long." << '\n';
    return 1;
  }
  input_str[i] = '\0';
  const int status = shulutkova::cmnSym(input_str, str_2, result_str, max_size);
  if (status != 0)
  {
    std::cerr << "Too short" << '\n';
    return 1;
  }
  std::cout << result_str << '\n';
  return 0;
}
namespace shulutkova
{
  int cmnSym(const char* str1, const char* str2, char* dest, size_t num)
  {
    size_t idx = 0;
    for (size_t i = 0; str1[i] != '\0'; ++i)
    {
      int found = 0;
      for (size_t j = 0; str2[j] != '\0'; ++j)
      {
        if (std::tolower(static_cast< unsigned char >(str1[i])) == std::tolower(static_cast< unsigned char >(str2[j])))
        {
          found = 1;
          break;
        }
      }
      if (found)
      {
        int already_in_dest = 0;
        for (size_t k = 0; k < idx; ++k)
        {
          if (dest[k] == str1[i])
          {
            already_in_dest = 1;
            break;
          }
        }
        if (!already_in_dest)
        {
          if (idx + 1 >= num)
          {
            return 1;
          }
          dest[idx++] = str1[i];
        }
      }
    }
    if (idx >= num)
    {
      return 1;
    }
    if (idx == 0)
    {
      return 1;
    }
    dest[idx] = '\0';
    return 0;
  }
}
