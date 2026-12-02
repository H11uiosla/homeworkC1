#include "module_a5.h"

void write_array(FILE *file, const int *array, int n) {
  for (int i = 0; i < n; i++) {
    if (i > 0) {
      fprintf(file, " ");
    }
    fprintf(file, "%d", array[i]);
  }
  fprintf(file, "\n");
}
