#include <stdio.h>
#include <math.h>
#include <stdint.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/wait.h>

// Variante du sujet de TP: affiche les i nombres premiers calculés, pas seulement le i-ème

void print(uint64_t tab[], int i);

void print_ith_primary(int i) {
  int index = 0;
  uint64_t values[i];
  values[index++] = 2;
  values[index++] = 3;
  int n = 5;
  while (index < i) {
    int v;
    for (v=0; v<index && sqrt(n)>=values[v]; ++v) {
      if (n % values[v] == 0) {
        break;
      }
    }
    if (n % values[v] != 0)
      values[index++] = n;
    n += 2;
  }
  print(values, i);
}

void print(uint64_t tab[], int i) {
  for (int idx=0; idx<i; ++idx) {
    printf("%lu ", tab[idx]);
  }
  printf("\n");
}

int main() {
  if (!fork()) {
    print_ith_primary(1000);
    exit(0);
  }
  if (!fork()) {
    print_ith_primary(98);
    exit(0);
  }
  wait(NULL); wait(NULL);
  return 0;
}
