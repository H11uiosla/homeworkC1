#include "module_a2.h"
#include "common.h"

static void swap(int *a, int *b) {
  int temp = *a;
  *a = *b;
  *b = temp;
}

void sort_even(int *array, int n) {
  for (int i = 0; i < n - STEP; i++) {
    for (int j = 0; j < n - i - STEP; j++) {
      if (array[j] > array[j + STEP]) {
        swap(array + j, array + j + STEP);
      }
    }
  }
}
