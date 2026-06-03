#include <iostream>

void putBin(int);

int main() {
  int value = 0;
  std::cin >> value;
  std::cout << std::endl;
  putBin(value);
  std::cout << std::endl;
  return 0;
}

void putBin(int value) {
  char bit;
  for (auto i = 31; i >= 0; i--) {
    bit = 0;
    bit = (value >> i) & 1;
    bit += 0x30;
    putchar(bit);
  }
}
