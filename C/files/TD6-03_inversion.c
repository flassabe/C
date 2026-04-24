#include <stdio.h>

int main() {
  int a=42, b=24, tmp;
  printf("a=%d, b=%d\n", a, b);
  tmp = a;
  a = b;
  b = tmp;
  printf("a=%d, b=%d\n", a, b);
  return 0;
}
