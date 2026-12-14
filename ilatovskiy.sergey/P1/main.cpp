#include <iostream>
int checkout(int number, char *status, int elem)
{
  if (number == 0 and elem < 4) {
    *status = '2';
    std::cerr << "введено недостаточно элементов\n";
  } else if (number == 0) {
    *status = '0';
  }
  return 0;
}
int main()
{
  int n1 = 0;
  int n2 = 0;
  int n3 = 0;
  int count = 0;
  int elem = 0;
  char status = 'w';
  if (!(std::cin >> n1)) {
    status = '1';
  } else {
    checkout(n1, &status, elem);
  }
  if (status == '1') {
    std::cerr << "введено не число\n";
    return 1;
  }
  if (status == '2') {
    return 2;
  }
  if (!(std::cin >> n2)) {
    status = '1';
  } else {
    checkout(n2, &status, elem);
  }
  if (status == '1') {
    std::cerr << "введено не число\n";
    return 1;
  }
  if (status == '2') {
    return 2;
  }
  elem = 2;
  while (status == 'w') {
    if (!(std::cin >> n3)) {
      status = '1';
    } else {
      ++elem;
      checkout(n3, &status, elem);
    }
    if (status == 'w') {
      if (n3 == n1 + n2) {
        count++;
      }
      n1 = n2;
      n2 = n3;
    }
  }

  if (status == '2') {
    return 2;
  }
  if (status == '0') {
    std::cout << count << "\n";
    return 0;
  }
  if (status == '1') {
    std::cerr << "введено не число\n";
    std::cout << count << "\n";
    return 1;
  }
}
